# Wiring

Do this with **no battery anywhere near the camera**. The order of the work, and the checks before the first power-up, are in [Part 6 and Part 7 of the build guide](build-guide.md#part-6-wire-it).

## Power

![Power wiring diagram](images/wiring-power.svg)

- **Battery side:** 22 AWG wire. The stretch from the battery mount to the fuse has no fuse of its own, so keep it to about 4 cm and sleeve all of it.
- **Everything after the power switch:** 26 AWG is fine, except the plug's wires, which are 22 AWG.
- The **heat cutout** is the only feed to the 24 V converter. If the film motor reaches about 60 °C, the cutout is meant to cut its power, whatever the program does. It resets by itself when it cools.
- The **diode** is meant to stop a USB cable from powering the motors. Take the battery off before you plug in USB all the same.

### What protects what

| Part | Meant to stop |
|---|---|
| 1.25 A slow-blow fuse | A short anywhere after it |
| Heat cutout, 60 °C | The film motor overheating, from a wrong setting, a jam or a hung program |
| 0.1 A resettable fuse | The take-up motor cooking itself when the film jams |
| 0.2 A resettable fuse | A short in the film light's wires, which the 12 V converter can't survive |
| 10 kΩ from VIO to EN | The film motor running with no program loaded |
| 1N5817 diode | USB feeding the converters and motors backward |

The most the camera should draw is estimated at 0.92 A, with a nearly empty battery and everything on.

## Signals

![Signal wiring diagram](images/wiring-signals.svg)

| RP2040-Zero | Goes to |
|---|---|
| 5V | The diode's striped end. Also the shutter sensor's supply |
| 3V3 | TMC2209 VIO, and one outer pin of the speed dial |
| GP2, GP3, GP4 | TMC2209 STEP, DIR, EN |
| GP6, GP7 | DRV8833 AIN1, AIN2 |
| GP8 | Shutter sensor's output |
| GP9 | Red record button, other leg to ground |
| GP26 | Speed dial's middle pin |
| GP27 | Between the two 10 kΩ resistors that run from AOUT1 to ground |
| GP16 | The board's own light. Nothing to wire |

**Check these yourself**

- Compare the shutter sensor's legs with its data sheet. The order drawn here is supply, ground, output, with the marked face toward you and the legs down.
- Join the DRV8833's sleep pin (SLP, STBY or EEP) to 3.3 V if your board isn't Pololu's.
- The film motor's coils are black with green, and red with blue. If your motor's colors differ, find the pairs with a meter: the two wires of one coil read about 24 Ω.

## Setting the film motor's current

Do this **before** you load the program. Many TMC2209 modules arrive set to about 0.9 A, more than four times what this motor can take.

| Sense resistors marked | Voltage from the small screw to ground |
|---|---|
| R110 | 0.28 V |
| R100 | 0.26 V |
| R150 | 0.37 V |

That sets about 0.2 A a phase.
