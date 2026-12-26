// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 imtracehi
// Regular 8 film camera: motor control program
// For the Waveshare RP2040-Zero. See ../README.md for how to load and use it.
//
// Two things run by interrupt, so nothing else can disturb them:
//   on_step()  once per microstep: speed, ramps, shutter position, stall check
//   on_tick()  1,000 times a second: take-up pull, dial and take-up speed readings
// The main loop only looks after the button, the status light and the watchdog.

#include <math.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/clocks.h"
#include "hardware/flash.h"
#include "hardware/irq.h"
#include "hardware/pio.h"
#include "hardware/pwm.h"
#include "hardware/sync.h"
#include "hardware/watchdog.h"
#include "ws2812.pio.h"

// ---------------------------------------------------------------- Wiring
#define PIN_STEP     2   // TMC2209 STEP
#define PIN_DIR      3   // TMC2209 DIR
#define PIN_EN       4   // TMC2209 EN. High = motor off. A 10k resistor also holds it high
#define PIN_TAKEUP   6   // DRV8833 AIN1. The motor sits between AOUT1 and ground
#define PIN_TAKEUP_B 7   // DRV8833 AIN2
#define PIN_SENSOR   8   // Shutter sensor, low while the magnet is near
#define PIN_BUTTON   9   // Record button to ground
#define PIN_LED     16   // Status light on the board itself
#define PIN_DIAL    26   // ADC0
#define PIN_SPEED   27   // ADC1: take-up motor's voltage, halved by two 10k resistors

// ---------------------------------------------------------------- Settings
#define SYS_KHZ          72000      // Divides exactly into all three film speeds
#define STEPS_PER_FRAME  1600       // 200 full steps x 8 microsteps, one turn a frame
#define RAMP_SECONDS     0.5f       // To full speed, and back down
#define START_RATE       1200       // Steps a second at the bottom of the ramp
#define PARK_DEGREES     102        // From the magnet's centre to the middle of "closed"
#define PARK_STEPS       (PARK_DEGREES * STEPS_PER_FRAME / 360)
#define STALL_STEPS      (STEPS_PER_FRAME * 3 / 2)  // No magnet for this long = stalled
#define SLIP_STEPS       160        // Magnet this far out of place = steps were lost
#define SETTLE_MS        140        // The driver measures the motor before it moves
#define HOLD_MS          1000       // Motor let go this long after it stops
#define RUN_ON_MS        150        // Take-up runs on to wind in the last slack
#define MAX_SHOT_MS      180000     // Longer than any 25 ft side, in case the button jams
#define MAX_FAULTS       3          // Then it stays off until the power is switched off

// Take-up motor: 75:1, 6 V, 180 rpm and 40 mA free, 0.36 A stalled
#define TU_RPM_PER_VOLT  33.8f
#define TU_VOLTS         4.9f
#define TU_OHMS          20.5f      // Motor, driver and the small resettable fuse
#define TU_NMM_PER_AMP   196.0f     // Torque at the spindle
#define TU_FREE_AMPS     0.040f     // Its own friction, until bench mode has measured it
#define TU_PULL_N        0.15f      // Pull on the film
#define TU_SPIN_UP       2.0e-6f    // Extra amps while it speeds up, for its own inertia
#define CORE_MM          9.5f
#define FLANGE_MM        25.4f
#define FRAME_MM         3.81f
#define TICK_US          1000
#define TICKS_A_CYCLE    10         // One to measure, then nine to drive
#define DRIVE_SHARE      0.9f
#define TU_PWM_TOP       2880       // 25 kHz, above hearing
#define TU_TEST_VOLTS    3.7f
#define TEST_SETTLE      200        // Cycles: two seconds to get going, then two to measure
#define TEST_DONE        400

static const uint16_t FPS[3] = {18, 24, 30};

// ---------------------------------------------------------------- Shared state
typedef enum { M_IDLE, M_UP, M_STEADY, M_WAIT, M_DOWN } move_t;
typedef enum { F_NONE, F_SHUTTER, F_TAKEUP } fault_t;

static volatile move_t  move = M_IDLE;
static volatile fault_t fault = F_NONE;
static volatile bool     stop_asked;
static volatile uint32_t steps_total, ticks;
static volatile uint32_t frames;              // Magnet passes in this shot
static volatile bool     last_step;

static uint16_t ramp[13000];                  // Clock counts for each step of the ramp
static uint32_t ramp_len, ramp_at, ramp_clock;

static uint16_t pos;                          // Step within the turn, 0..1599
static uint16_t mark_on, mark;                // Where the magnet came on, and its centre
static bool     mark_known, mark_locked;
static bool     sensor_now;
static uint8_t  sensor_same;
static uint32_t since_mark;

static volatile float film_mm_s;              // Film speed now
static volatile float dial = 0.5f;            // 0..1
static volatile float tu_volts;               // Take-up motor's own voltage: its speed
static volatile bool  tu_on, tu_test;
static float tu_radius = 20.0f, tu_boost;      // A guess, until the first shot shows it
static uint32_t tu_slow_ticks;
static float test_amps; static uint32_t test_ticks;
static uint tu_slice;

typedef struct { uint32_t magic; float free_amps, pull_n; uint32_t check; } saved_t;
static saved_t saved = {0x38726567, TU_FREE_AMPS, TU_PULL_N, 0};
static bool measured;                         // Bench mode has measured the take-up motor
#define SAVE_AT (PICO_FLASH_SIZE_BYTES - FLASH_SECTOR_SIZE)

static uint slice;

// ---------------------------------------------------------------- Small helpers
static inline void motor_off(void) { gpio_put(PIN_EN, 1); }
static inline void motor_on(void)  { gpio_put(PIN_EN, 0); }
static inline uint16_t wrap(int32_t p) { p %= STEPS_PER_FRAME; return p < 0 ? p + STEPS_PER_FRAME : p; }
static inline int32_t apart(uint16_t a, uint16_t b) {
  int32_t d = (int32_t)a - b;
  if (d > STEPS_PER_FRAME / 2) d -= STEPS_PER_FRAME;
  if (d < -STEPS_PER_FRAME / 2) d += STEPS_PER_FRAME;
  return d < 0 ? -d : d;
}
static float clampf(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

// ---------------------------------------------------------------- Film motor
static void stop_steps(void) {
  pwm_set_enabled(slice, false);
  pwm_set_gpio_level(PIN_STEP, 0);
  pwm_set_counter(slice, 0);
  film_mm_s = 0;
  move = M_IDLE;
}

static void give_up(fault_t why) {            // Everything off, at once
  motor_off();
  pwm_set_both_levels(tu_slice, 0, 0);
  tu_on = false;
  stop_steps();
  fault = why;
}

// The magnet has just left the sensor. Its centre is halfway between "on" and "off".
static void magnet_passed(void) {
  uint16_t width = wrap((int32_t)pos - mark_on);
  if (width > STEPS_PER_FRAME / 4) return;    // Too wide to be one clean pass
  uint16_t centre = wrap(mark_on + width / 2);
  if (mark_locked && apart(centre, mark) > SLIP_STEPS) { give_up(F_SHUTTER); return; }
  mark = centre;
  mark_known = true;
  mark_locked = true;
  since_mark = 0;
  frames++;
}

static void on_step(void) {
  pwm_clear_irq(slice);                       // A step pulse has just started
  if (last_step) { last_step = false; stop_steps(); return; }   // Not a pulse: that was the end
  steps_total++;
  if (++pos >= STEPS_PER_FRAME) pos = 0;

  bool near = !gpio_get(PIN_SENSOR);
  if (near == sensor_now) sensor_same = 0;
  else if (++sensor_same >= 3) {
    sensor_now = near;
    sensor_same = 0;
    if (near) mark_on = pos;
    else { magnet_passed(); if (fault) return; }
  }
  if (++since_mark > STALL_STEPS) { give_up(F_SHUTTER); return; }

  switch (move) {
    case M_UP:
      if (stop_asked) { move = M_WAIT; }
      else if (++ramp_at >= ramp_len - 1) { ramp_at = ramp_len - 1; move = M_STEADY; }
      break;
    case M_STEADY:
      if (stop_asked) move = M_WAIT;
      break;
    case M_WAIT:                              // Slow down so that it ends with the shutter closed
      if (mark_known && pos == wrap((int32_t)mark + PARK_STEPS - (int32_t)ramp_at - 1)) move = M_DOWN;
      break;
    case M_DOWN:
      if (ramp_at == 0) { pwm_set_gpio_level(PIN_STEP, 0); last_step = true; return; }
      ramp_at--;
      break;
    default: return;
  }
  pwm_set_wrap(slice, ramp[ramp_at] - 1);     // Takes effect at the next step, without a glitch
}

// Constant acceleration, worked out once for each start. The last entry is exact.
static void plan_ramp(uint32_t rate, uint32_t clock_hz) {
  ramp_clock = clock_hz;
  float v0 = rate < START_RATE ? rate : START_RATE, v1 = rate;
  uint32_t n = 1;
  if (v1 > v0) {
    float a = (v1 - v0) / RAMP_SECONDS;
    n = (uint32_t)((v1 * v1 - v0 * v0) / (2 * a)) + 1;
    for (uint32_t i = 0; i < n; i++) ramp[i] = (uint16_t)(clock_hz / sqrtf(v0 * v0 + 2 * a * i) + 0.5f);
  }
  ramp[n - 1] = clock_hz / rate;
  ramp_len = n;
}

static void start_film(bool slow) {
  ramp_at = 0;
  stop_asked = last_step = false;
  mark_locked = false;                        // The shutter may have been turned by hand
  mark_known = false;
  since_mark = 0;
  frames = 0;
  sensor_same = 0;
  sensor_now = !gpio_get(PIN_SENSOR);
  mark_on = pos;
  if (sensor_now) mark_on = wrap((int32_t)pos - STEPS_PER_FRAME / 2);  // Skip a half-seen pass
  pwm_set_clkdiv_int_frac(slice, slow ? 10 : 1, 0);
  pwm_set_wrap(slice, ramp[0] - 1);
  pwm_set_gpio_level(PIN_STEP, slow ? 36 : 360);               // 5 microseconds high
  pwm_set_counter(slice, ramp[0] - 1);
  pwm_clear_irq(slice);
  move = ramp_len > 1 ? M_UP : M_STEADY;
  pwm_set_enabled(slice, true);
}

// ---------------------------------------------------------------- Take-up motor
static uint16_t read_adc(uint input) {
  adc_select_input(input);
  uint32_t sum = 0;
  for (int i = 0; i < 4; i++) sum += adc_read();
  return sum / 4;
}

// AIN1 and AIN2 both low: the motor coasts. AIN1 high: AOUT1 is at 5 V while AIN2 is low, and at
// ground while it's high, so the motor sees a clean average voltage.
static void takeup_coast(void) { pwm_set_both_levels(tu_slice, 0, 0); }
static void takeup_volts(float v) {
  int32_t up = (int32_t)(v / TU_VOLTS * TU_PWM_TOP);
  up = up < 0 ? 0 : up > TU_PWM_TOP ? TU_PWM_TOP : up;
  pwm_set_both_levels(tu_slice, TU_PWM_TOP, TU_PWM_TOP - up);
}

// The motor coasts for a millisecond, and is then a generator: its voltage tells how fast the
// spool turns. Film speed and spool speed give the radius of the roll, and so the current for an
// even pull. For the next nine milliseconds it gets just the voltage that drives that current.
static bool on_tick(repeating_timer_t *t) {
  uint32_t phase = ticks++ % TICKS_A_CYCLE;
  if (!tu_on || fault || phase == 0) takeup_coast();
  if (phase != 1) return true;

  float volts = read_adc(1) * (3.3f / 4096) * 2;
  tu_volts += (volts - tu_volts) * 0.3f;
  dial += (read_adc(0) / 4095.0f - dial) * 0.3f;

  uint32_t rate = 0;
  move_t m = move;
  if (m != M_IDLE) rate = ramp_clock / ramp[ramp_at];
  film_mm_s = rate * FRAME_MM / STEPS_PER_FRAME;

  if (!tu_on || fault) return true;

  if (tu_test) {                              // Bench mode: spin freely, and measure the friction
    float amps = (TU_TEST_VOLTS - tu_volts) / TU_OHMS * DRIVE_SHARE;
    if (++test_ticks > TEST_SETTLE) test_amps += (amps - test_amps) * 0.04f; else test_amps = amps;
    takeup_volts(TU_TEST_VOLTS);
    return true;
  }

  float mm_s = film_mm_s;
  float turn = tu_volts * TU_RPM_PER_VOLT * 6.2832f / 60;      // Radians a second
  float least = mm_s / FLANGE_MM;                              // A full spool turns this fast
  if (mm_s > 25 && turn > 0.5f * least)
    tu_radius += (clampf(mm_s / turn, CORE_MM, FLANGE_MM) - tu_radius) * 0.02f;
  // Motors differ by a fifth in speed, so only a much slower spool counts as lagging.
  if (mm_s > 25 && turn < 0.6f * least) tu_boost += 0.04f; else tu_boost -= 0.04f;
  tu_boost = clampf(tu_boost, 0, 3);
  if (mm_s > 60 && turn < 0.4f * least) tu_slow_ticks++; else tu_slow_ticks = 0;
  if (tu_slow_ticks > 1000000 / (TICK_US * TICKS_A_CYCLE)) { give_up(F_TAKEUP); return true; }

  float amps = saved.free_amps + saved.pull_n * tu_radius / TU_NMM_PER_AMP;
  float own = tu_volts;
  if (m == M_UP) {                            // Speeding up: don't wait for the reading to catch up
    float coming = 0.95f * mm_s / tu_radius * 60 / 6.2832f / TU_RPM_PER_VOLT;
    if (coming > own) own = coming;
    amps += TU_SPIN_UP * ramp_clock / ramp[ramp_len - 1] / tu_radius;
  }
  takeup_volts(own + amps / DRIVE_SHARE * TU_OHMS + tu_boost);
  return true;
}

static void takeup_start(bool test) {
  tu_boost = 0; tu_slow_ticks = 0;
  test_ticks = 0; test_amps = 0;
  tu_test = test;
  tu_on = true;
}

// ---------------------------------------------------------------- Saved settings
static uint32_t checksum(const saved_t *s) {
  uint32_t w[3], c = 0x5a5a1234;
  memcpy(w, s, sizeof w);
  for (int i = 0; i < 3; i++) c = (c ^ w[i]) * 16777619u;
  return c;
}

static void load_saved(void) {
  saved_t s;
  memcpy(&s, (const void *)(XIP_BASE + SAVE_AT), sizeof s);
  if (s.magic != saved.magic || s.check != checksum(&s)) return;
  if (!(s.free_amps > 0.005f && s.free_amps < 0.12f && s.pull_n > 0.02f && s.pull_n < 0.6f)) return;
  saved = s;
  measured = true;
}

static void store_saved(void) {               // Only ever while both motors are off
  static uint8_t page[FLASH_PAGE_SIZE];
  saved.check = checksum(&saved);
  memset(page, 0xff, sizeof page);
  memcpy(page, &saved, sizeof saved);
  watchdog_enable(4000, true);
  uint32_t irq = save_and_disable_interrupts();
  flash_range_erase(SAVE_AT, FLASH_SECTOR_SIZE);
  flash_range_program(SAVE_AT, page, sizeof page);
  restore_interrupts(irq);
  watchdog_enable(500, true);
}

// ---------------------------------------------------------------- Status light, bench mode only
// The camera has film in it the rest of the time, so the light then stays dark.
static void light(uint8_t blue, uint8_t white) {
  static uint32_t shown = 1;
  uint32_t grb = ((uint32_t)white << 24) | ((uint32_t)white << 16) | ((uint32_t)(white ? white : blue) << 8);
  if (grb == shown) return;
  shown = grb;
  pio_sm_put(pio0, 0, grb);
}

// ---------------------------------------------------------------- Main
static bool button(void) {                    // Debounced: 15 ms to press, 30 ms to let go
  static bool down; static uint32_t since;
  bool raw = !gpio_get(PIN_BUTTON);
  uint32_t now = to_ms_since_boot(get_absolute_time());
  if (raw == down) since = now;
  else if (now - since >= (down ? 30 : 15)) down = raw;
  return down;
}

static uint32_t loop_ticks, loop_tick_ms, loop_steps, loop_step_ms;
static void stay_awake(void) {                // Feed the watchdog only if both interrupts are alive
  uint32_t now = to_ms_since_boot(get_absolute_time());
  if (ticks != loop_ticks) { loop_ticks = ticks; loop_tick_ms = now; }
  if (steps_total != loop_steps || move == M_IDLE) { loop_steps = steps_total; loop_step_ms = now; }
  if (now - loop_tick_ms < 100 && now - loop_step_ms < 100) watchdog_update();
}

static bool wait_until(uint32_t end) {        // False if the button was let go meanwhile
  while ((int32_t)(end - to_ms_since_boot(get_absolute_time())) > 0) {
    stay_awake();
    if (!button()) return false;
  }
  return true;
}

int main(void) {
  // First of all, both motors off.
  gpio_init(PIN_EN); gpio_put(PIN_EN, 1); gpio_set_dir(PIN_EN, GPIO_OUT);
  gpio_init(PIN_TAKEUP); gpio_put(PIN_TAKEUP, 0); gpio_set_dir(PIN_TAKEUP, GPIO_OUT);
  gpio_init(PIN_TAKEUP_B); gpio_put(PIN_TAKEUP_B, 0); gpio_set_dir(PIN_TAKEUP_B, GPIO_OUT);
  gpio_init(PIN_DIR); gpio_put(PIN_DIR, 0); gpio_set_dir(PIN_DIR, GPIO_OUT);
  gpio_init(PIN_BUTTON); gpio_pull_up(PIN_BUTTON);
  gpio_init(PIN_SENSOR); gpio_pull_up(PIN_SENSOR);
  set_sys_clock_khz(SYS_KHZ, true);

  bool crashed = watchdog_caused_reboot();
  load_saved();

  adc_init(); adc_gpio_init(PIN_DIAL); adc_gpio_init(PIN_SPEED);
  uint offset = pio_add_program(pio0, &ws2812_program);
  ws2812_program_init(pio0, 0, offset, PIN_LED, 800000, false);
  light(0, 0);

  slice = pwm_gpio_to_slice_num(PIN_STEP);
  pwm_config c = pwm_get_default_config();
  pwm_init(slice, &c, false);
  pwm_set_gpio_level(PIN_STEP, 0);
  gpio_set_function(PIN_STEP, GPIO_FUNC_PWM);
  pwm_clear_irq(slice);
  pwm_set_irq_enabled(slice, true);
  irq_set_exclusive_handler(PWM_IRQ_WRAP, on_step);
  irq_set_priority(PWM_IRQ_WRAP, PICO_HIGHEST_IRQ_PRIORITY);
  irq_set_enabled(PWM_IRQ_WRAP, true);

  tu_slice = pwm_gpio_to_slice_num(PIN_TAKEUP);
  pwm_config d = pwm_get_default_config();
  pwm_config_set_wrap(&d, TU_PWM_TOP - 1);
  pwm_init(tu_slice, &d, true);
  pwm_set_both_levels(tu_slice, 0, 0);
  gpio_set_function(PIN_TAKEUP, GPIO_FUNC_PWM);
  gpio_set_function(PIN_TAKEUP_B, GPIO_FUNC_PWM);

  static repeating_timer_t timer;
  add_repeating_timer_us(-TICK_US, on_tick, NULL, &timer);
  watchdog_enable(500, true);

  // The button held while the power comes on means bench mode. Nothing turns until it's let go.
  for (int i = 0; i < 40; i++) { sleep_ms(2); button(); stay_awake(); }
  bool bench = button() && !crashed;
  while (button()) { stay_awake(); light(bench ? 24 : 0, 0); }

  bool first = bench, setup = false;          // Bench mode's first press can be the slow one
  bool armed = true, awake = false, last_down = false;
  uint32_t stopped_ms = 0, started_ms = 0, shot_faults = 0;
  float dial_was = 0;
  bool shooting = false, tuning = false, need_save = false;

  for (;;) {
    stay_awake();
    uint32_t now = to_ms_since_boot(get_absolute_time());
    bool down = button();

    if (fault && shooting) {                  // Off already: just take note of it
      shooting = tuning = false;
      armed = false;
      awake = false;
      shot_faults++;
    }

    // Until bench mode has measured the take-up, the camera won't film: it could jam a roll.
    if (!shooting && down && !last_down && armed && shot_faults < MAX_FAULTS && (measured || bench)) {
      fault = F_NONE;
      int zone = dial < 0.42f ? 0 : dial > 0.58f ? 2 : 1;      // Fixed for the whole shot
      dial_was = dial;
      // Slow, and measuring, only with the dial at 18 or when nothing has been measured yet.
      // At 24 or 30 it runs at speed, so a scrap roll can be tried without spoiling the measurement.
      setup = bench && (!measured || (first && zone == 0));
      takeup_start(setup);
      if (!awake) {
        motor_on();
        sleep_ms(2);
        gpio_set_function(PIN_STEP, GPIO_FUNC_SIO);            // One step wakes the driver up
        gpio_init(PIN_STEP); gpio_set_dir(PIN_STEP, GPIO_OUT);
        gpio_put(PIN_STEP, 1); sleep_us(5); gpio_put(PIN_STEP, 0);
        gpio_set_function(PIN_STEP, GPIO_FUNC_PWM);
        if (++pos >= STEPS_PER_FRAME) pos = 0;
        awake = true;
      }
      uint32_t settled = to_ms_since_boot(get_absolute_time()) + SETTLE_MS;
      // Slow mode runs from a tenth of the clock.
      plan_ramp(setup ? 800 : FPS[zone] * STEPS_PER_FRAME, setup ? SYS_KHZ * 100 : SYS_KHZ * 1000);
      if (wait_until(settled)) {
        start_film(setup);
        shooting = true;
        tuning = false;
        started_ms = to_ms_since_boot(get_absolute_time());
      } else {
        tu_on = false;
        stopped_ms = to_ms_since_boot(get_absolute_time());
      }
      down = button();
      now = to_ms_since_boot(get_absolute_time());
    }

    if (shooting && !fault) {
      now = to_ms_since_boot(get_absolute_time());
      if (!down || now - started_ms > MAX_SHOT_MS) {
        if (down) armed = false;              // Button jammed: it must be let go first
        stop_asked = true;
      }
      if (bench && !setup && !stop_asked && now - started_ms > 1000) {
        if (dial > dial_was + 0.08f || dial < dial_was - 0.08f) tuning = true;
        if (tuning) saved.pull_n = 0.05f + 0.40f * dial;       // Turn the dial to set the pull
      }
      if (now - started_ms > 5000 && !setup) shot_faults = 0;
      if (move == M_IDLE && !fault) {         // Parked, with the shutter closed
        shooting = false;
        stopped_ms = now;
        if (setup) {
          tu_on = false;
          float a = test_amps;
          if (test_ticks > TEST_DONE) {
            if (tu_volts > 1.0f && a > 0.008f && a < 0.11f) { saved.free_amps = a; first = false; measured = true; need_save = true; }
            else { fault = F_TAKEUP; shot_faults = 0; }
          }
        }
        else first = false;
        if (tuning) need_save = true;
        setup = tuning = false;
      }
    }

    if (!shooting) {
      if (tu_on && now - stopped_ms > RUN_ON_MS) tu_on = false;
      if (awake && now - stopped_ms > HOLD_MS) { motor_off(); awake = false; }
      if (!down) armed = true;
      if (need_save && !awake && !tu_on) { store_saved(); need_save = false; loop_tick_ms = to_ms_since_boot(get_absolute_time()); }
    }
    last_down = down;

    // Bench mode's light. Blue and white only, since boards differ in which way round red and green are.
    if (bench) {
      uint32_t beat = now % 2000;
      if (fault) {                            // White blinks: 1 shutter, 2 take-up
        uint32_t n = beat / 350;
        light(0, n < (uint32_t)fault && beat % 350 < 150 ? 40 : 0);
      } else if (shooting && setup) light(test_ticks > TEST_DONE || now % 200 < 100 ? 40 : 0, 0);
      else if (shooting) light(40, 0);
      else if (!gpio_get(PIN_SENSOR)) light(0, 24);            // The magnet is at the sensor
      else {                                  // Blue blinks: 1, 2 or 3 for 18, 24 or 30
        uint32_t n = beat / 300, want = dial < 0.42f ? 1 : dial > 0.58f ? 3 : 2;
        light(n < want && beat % 300 < 120 ? 24 : 0, 0);
      }
    }
  }
}
