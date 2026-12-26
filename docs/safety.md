# Safety

> [!WARNING]
> This is a design that nobody has built yet. The protections described here are **meant to** prevent harm. None of them has been tested on real hardware. Have someone qualified check your finished wiring before a battery goes on, and build it at your own risk.

## Before you build

- **The battery is the biggest hazard.** A Sony NP-F pack can deliver many amps into a short circuit, enough to start a fire. Work with every battery away from the camera until the build guide tells you otherwise, and take it off before every soldering repair.
- **The film motor can get hot enough to burn you** if its driver isn't set. Set the current before you load the program, and never leave out or bridge the heat cutout. No fuse would catch that fault.
- **Never look at or near the sun** through the lens, the finder or a magnifier. It can injure your eye, and burn the inside of the camera.
- **Ventilate** when you solder, melt in inserts, spray paint or use epoxy. Press the T-nut in hot *before* any epoxy goes near it.
- **Keep fingers off the belt and claw** whenever a battery is on. The motor can start without warning if something is miswired.

## Known weak spots

These are open, and good places to help.

- The first few centimeters of wire, from the battery mount to the fuse, rely on the battery's own protection.
- The heat cutout resets itself. If the film motor cools, power comes back to its driver. The program is meant to keep the motor stopped until you let go of the button and press again.
- The cutout could trip in normal use on a hot day with many rolls back to back.
- The take-up motor's 0.1 A resettable fuse trips on a jam by only a thin margin. The program is also meant to stop both motors about a second into a jam.
- There is no low-battery cutoff. Take the battery off when you put the camera away.
- The battery plate's wire size, and whether it has a fuse of its own, are unknown.
- The film light should stay under 7.5 W a meter of strip. A stronger strip could get too hot for the plastic.

## What has been checked, and how

| What | How | Result |
|---|---|---|
| Parts fit together | CAD, at rest and in motion | No overlaps beyond the few intended contacts |
| Light leaks | Light paths traced through the CAD model | No open path to the film wider than about 0.35 mm. Thinner gaps would not show up |
| Tripod mount, 1 lb load | Stress simulation | Estimated pass, with a safety factor of about 50 |
| Battery knocked sideways, about 3 kg | Stress simulation | Estimated pass, with a thin margin of about 3 |
| Motor program | Run on a simulated RP2040 with a model of the motors and film | Exactly 18, 24 and 30 fps for a full side. Stops on jams, a lost sensor, a loose wire and a hang |
| Electronics | Review of the design against data sheets | Three faults found and designed out |
| Anything printed, soldered, spun, loaded or filmed | **Not done** | Unknown |
