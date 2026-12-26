// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 imtracehi
// Runs the camera's program on a simulated board. Usage: node run.mjs speeds|side|jam|takeup|sensor|button|bench|hang|all
import { Rig } from './rig.mjs';
let bad = 0;
const check = (ok, what) => { console.log((ok ? '  ok    ' : '  FAIL  ') + what); if (!ok) bad++; };
const DIAL = { 18: 0.1, 24: 0.5, 30: 0.9 }, near = (a, b, d) => Math.abs(a - b) <= d;
const deg = (r) => r.angle * 0.225, fps = (r) => r.rate / 1600;
const saved = (r) => new DataView(r.mcu.flash.buffer, 0x1ff000, 16).getFloat32(4, true) * 1000;

const tests = {
  speeds() {
    const r = new Rig({ dial: 0.5 }); r.run(0.3);
    check(r.en && r.steps === 0, 'nothing moves at power-on');
    for (const f of [18, 24, 30]) {
      r.dial = DIAL[f]; r.run(0.2); r.times = []; const t0 = r.t; r.press(true); r.run(2);
      const p = r.times.slice(1).map((t, i) => t - r.times[i]), want = 1e9 / (f * 1600);
      const k = p.findIndex((x, i) => i > 10 && Math.abs(x - want) < 1), steady = p.slice(k);
      check(steady.every((x) => Math.abs(x - want) < 1), `${f} fps: every step is on time`);
      check(r.times[k] / 1e9 - t0 < 0.75, `${f} fps: full speed after ${((r.times[k] / 1e9 - t0) * 1000).toFixed(0)} ms`);
      r.press(false); r.run(1.7);
      check(near(deg(r), 102, 2), `${f} fps: parks at ${deg(r).toFixed(1)} degrees, shutter closed from 12 to 192`);
      check(r.en, `${f} fps: motor let go afterwards`);
    }
  },
  side() {
    for (const f of [30, 24, 18]) {
      const r = new Rig({ dial: DIAL[f], film: true, r: 9.5 }); r.keep = false; r.tu.grow = true; r.run(0.3);
      r.press(true); r.run(1.5); const s = r.steps, t = r.lastStep; r.meas = true; r.tu.drag = 0; r.run(2100 / f);
      const rate = (r.steps - s) / 1600 / ((r.lastStep - t) / 1e9), m = r.tu;
      check(near(rate, f, 1e-6) && !r.u8('fault'), `${f} fps for a whole side: ${rate.toFixed(6)} fps`);
      check(m.minT > 0.08 && m.maxT < 0.3 && m.drag < 0.1, `${f} fps: pull on the film stays between ${m.minT.toFixed(2)} and ${m.maxT.toFixed(2)} N`);
    }
  },
  jam() {
    let r = new Rig({ dial: 0.9 }); r.run(0.3); r.press(true); r.run(2); const t = r.t; r.shaftOk = false; r.log = []; r.run(1);
    check(r.en && r.log[0][0] - t < 0.1, `motor stops turning: driver off after ${((r.log[0][0] - t) * 1000).toFixed(0)} ms`);
    r.shaftOk = true; const s = r.steps; r.run(2); check(r.steps === s, 'stays off while the button is held');
    r.press(false); r.run(0.2); r.press(true); r.run(1.5); check(near(fps(r), 30, 0.01), 'runs again after letting go');
    r = new Rig({ dial: 0.1 }); r.run(0.3); r.shaftOk = false; let n = 0;
    for (let i = 0; i < 5; i++) { const a = r.steps; r.press(true); r.run(3); if (r.steps > a) n++; r.press(false); r.run(0.3); }
    check(n === 3, 'locks after three faults in a row');
  },
  takeup() {
    let r = new Rig({ dial: 0.5, film: true, r: 14 }); r.run(0.3); r.press(true); r.run(2); const t = r.t; r.log = []; r.tu.hold = true; r.run(2);
    check(r.u8('fault') === 2 && r.en, `lower spool jams: both motors off after ${((r.log[0][0] - t) * 1000).toFixed(0)} ms`);
    r = new Rig({ dial: 0.1, film: true }); r.tu.wire = false; r.run(0.3); r.press(true); r.run(3);
    check(r.u8('fault') === 2 && r.en, 'speed wire loose: stops');
  },
  sensor() {
    let r = new Rig({ dial: 0.5 }); r.run(0.3); r.sensorOk = false; r.press(true); r.run(2); check(r.u8('fault') === 1 && r.en, 'sensor unplugged: stops');
    r = new Rig({ dial: 0.5 }); r.sensorStuck = true; r.run(0.3); r.press(true); r.run(2); check(r.u8('fault') === 1 && r.en, 'sensor stuck on: stops');
    r = new Rig({ dial: 0.5 }); r.run(0.3); r.press(true); r.run(2); r.angle = (r.angle + 1300) % 1600; r.run(0.5); check(r.u8('fault') === 1 && r.en, '300 lost steps: stops');
  },
  button() {
    let r = new Rig({ dial: 0.5 }); r.run(0.3);
    for (let i = 0; i < 10; i++) { r.press(true); r.run(0.004); r.press(false); r.run(0.004); }
    check(r.steps === 0, 'a bouncing contact starts nothing');
    r.press(true); r.run(2); r.press(false); r.run(0.01); r.press(true); r.run(1); check(near(fps(r), 24, 0.01), 'a 10 ms dropout doesn’t stop a shot');
    r.dial = 0.95; r.run(1); check(near(fps(r), 24, 0.01), 'turning the dial during a shot does nothing');
    for (const [d, a] of [[0.16, 0], [0.2, 1500], [0.4, 30], [0.7, 700]]) { r = new Rig({ dial: 0.5, angle: a }); r.run(0.3); r.press(true); r.run(d); r.press(false); r.run(3.5); check(near(deg(r), 102, 2) && !r.u8('fault'), `a ${d} s press still parks closed`); }
    r = new Rig({ dial: 0.5, down: true }); r.run(3); check(r.steps === 0 && r.en, 'held while switching on: nothing moves');
    r = new Rig({ dial: 0.5, fresh: true }); r.run(0.3); r.press(true); r.run(1); check(r.steps === 0 && r.en, 'won’t film until the take-up has been measured');
  },
  bench() {
    const enter = (o) => { const r = new Rig({ ...o, down: true }); r.run(0.4); r.press(false); r.run(0.3); return r; };
    let r = enter({ dial: 0.1, i0: 0.05 }); r.press(true); r.run(5.5); check(near(1600 / r.rate, 2, 0.01), 'first press at 18 turns once in two seconds');
    r.press(false); r.run(4.5); check(r.saves === 1 && near(saved(r), 50, 5), `measures the take-up: ${saved(r).toFixed(1)} mA, really 50`);
    r.press(true); r.run(2); check(near(fps(r), 18, 0.01), 'the next press runs at 18 fps'); r.press(false); r.run(2.5);
    const flash = r.mcu.flash.slice(0x1ff000, 0x200000);
    r = enter({ dial: 0.5, flash, film: true, r: 14 }); r.press(true); r.run(2.5); check(near(fps(r), 24, 0.01), 'with the dial at 24, scrap film runs at speed'); 
    r.dial = 0.9; r.run(0.5); r.press(false); r.run(2.5); check(r.saves === 1 && near(saved(r), 50, 5), 'turning the dial saves the pull, and leaves the measurement alone');
  },
  hang() {
    const r = new Rig({ dial: 0.5 }); r.run(0.3); r.press(true); r.run(2); const t = r.t;
    r.mcu.core.PM = true; r.mcu.writeUint16(0x20041000, 0xe7fe); r.mcu.core.PC = 0x20041000;
    try { r.run(0.8); } catch (e) { if (e.message !== 'watchdog') throw e; }
    check(r.watchdog - t > 0 && r.watchdog - t < 0.6, `hung program: the board resets after ${((r.watchdog - t) * 1000).toFixed(0)} ms`);
  },
};
const pick = process.argv[2];
if (pick !== 'all' && !tests[pick]) { console.error('Pick one of: ' + Object.keys(tests).join(', ') + ', all'); process.exit(2); }
for (const n of pick === 'all' ? Object.keys(tests) : [pick]) { console.log(n); tests[n](); }
console.log(bad ? `${bad} failed` : 'all passed');
process.exit(bad ? 1 : 0);
