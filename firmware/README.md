# Motor program

For the Waveshare RP2040-Zero. **[`regular-8-camera.uf2`](regular-8-camera.uf2)** is ready to load.

## Load it

1. Take the camera's battery off. Never have USB and the battery on together.
2. Hold **BOOT** on the RP2040-Zero while you plug it into a computer.
3. Drag `regular-8-camera.uf2` onto the drive called `RPI-RP2`. The drive vanishes when it's done.
4. Unplug the cable.

Then go through the bench tests in the [build guide](../docs/build-guide.md#part-7-first-power-program-and-bench-tests). [Using the camera](../docs/using-the-camera.md#bench-mode) explains bench mode, and [Wiring](../docs/wiring.md#signals) has the pins.

## Change it

The settings are at the top of [`src/main.c`](src/main.c): film speeds, ramp time, where the shutter parks, and the figures for the take-up motor.

You need CMake, `arm-none-eabi-gcc`, and the [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk) 1.5.1.

```sh
export PICO_SDK_PATH=/path/to/pico-sdk
cmake -S src -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The new file is `build/regular-8-camera.uf2`.

## Test it without a camera

[`test`](test) runs the compiled program on a simulated RP2040, with a model of the shutter, the take-up motor and the film around it. See its [README](test/README.md).

## What it does

- Steps the film motor from a hardware timer, at exactly 18, 24 or 30 turns a second.
- Ramps up and down over half a second, and stops with the shutter closed.
- Turns the film motor off a second after it stops.
- Stops both motors if the shutter's magnet doesn't come round on time, or the lower spool stops turning.
- Keeps an even pull on the film as the roll grows.
- Stays stopped after a fault until the button is let go and pressed again. After three in a row, until the power is switched off and on.
- Resets the board if the program hangs.

Nobody has run it on a real camera yet.
