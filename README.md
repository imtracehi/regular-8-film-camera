# Regular 8 film camera

**An open source movie camera for real 8 mm film, that you can 3D print and build at home.**

![The camera from the front](docs/images/hero.jpg)

**See it move:** the features, the exploded view and the film mechanism at work, in 1 min 42 s.

[![Moving preview of the overview video](docs/video/preview.webp)](docs/video/README.md)

Tap it to watch the whole thing, or [download the video with sound](docs/video/regular-8-overview.mp4?raw=true) (1080p, 26 MB).

It shoots Regular 8 (Double 8) film at a steady 18, 24 or 30 frames a second, takes C-mount lenses, and runs on an ordinary Sony NP-F battery. You look straight through the lens, with no electronics in the finder. A 1950s jet-age shell goes around it.

> [!WARNING]
> **This is a design, not a proven camera. Nobody has built one yet.** It has been checked in CAD, in simulation and against data sheets, but never on a bench. Read [Safety](docs/safety.md) before you start, and have someone who knows electronics check your wiring before a battery goes on. If you build any part of it, please [say how it went](CONTRIBUTING.md).

## At a glance

| | |
|---|---|
| **Film** | Regular 8 / Double 8, on 25 ft camera spools. Not Super 8 |
| **Speeds** | 18, 24 and 30 fps, timed by a crystal |
| **Shutter** | 180°: 1/36, 1/48 and 1/60 s |
| **Lens** | Any C-mount lens whose rear glass sticks out no more than 2.5 mm |
| **Finder** | Optical, through the lens. It takes one stop of light |
| **Running time** | About 1:50, 1:25 or 1:05 for each side of a 25 ft roll |
| **Power** | Sony NP-F battery on top, over the lens |
| **Light** | A soft LED film light in the hub, for close-ups |
| **Support** | 1/4-20 tripod thread under the lens |
| **Made from** | 3D prints, small ready-made electronics modules, and parts you can order. No custom circuit board |

## Pictures

| | |
|---|---|
| ![From behind](docs/images/rear.jpg) | ![Film door open](docs/images/door-open.jpg) |
| From behind, with the eyepiece, dial and record button | The film door open, with film threaded |
| ![Film light on](docs/images/light-on.jpg) | ![Cutaway](docs/images/cutaway.jpg) |
| The film light | Cut away, to show the light's path to the film and the finder |

## Exploded view

![Exploded view with numbers](docs/images/exploded-numbered.jpg)

<!-- CALLOUTS -->
<details>
<summary><b>What the numbers mean</b> (tap to open)</summary>

| No. | Part | | No. | Part | | No. | Part | |
|---|---|---|---|---|---|---|---|---|
| 1 | Your C-mount lens | Buy | 26 | Film body | Print | 51 | Take-up spool spindle | Print |
| 2 | Turbine bezel | Print | 27 | Tripod T-nut | Buy | 52 | Film spools, 25 ft Double 8 ×2 | Buy |
| 3 | Front plate with C-mount | Print | 28 | Felt round the battery wires | Buy | 53 | Film, Double 8 | Buy |
| 4 | Front screws, M3 × 16 mm countersunk ×4 | Buy | 29 | NP-F battery mount | Buy | 54 | Film door felt | Buy |
| 5 | Light lens | Print | 30 | Battery mount screws, M3 × 6 mm button head ×4 | Buy | 55 | Film door | Print |
| 6 | LED strip pieces, 12 V ×3 | Buy | 31 | NP-F battery | Buy | 56 | Hinge pin, M3 × 40 mm button head screw | Buy |
| 7 | Light panel | Print | 32 | Film motor, NEMA 8 stepper | Buy | 57 | Door latch key | Print |
| 8 | Light screw, M3 white nylon | Buy | 33 | Finder relay lens | Buy | 58 | Door latch hook | Print |
| 9 | Shutter bearings, MR84 ×2 | Buy | 34 | Finder tube | Print | 59 | Latch screw, M3 × 16 mm countersunk | Buy |
| 10 | Shutter belt, GT2 closed loop | Buy | 35 | Finder tube screws, M3 × 6 mm button head ×2 | Buy | 60 | Take-up gear motor, N20, with its shaft | Buy |
| 11 | Shutter pulley, 20 teeth | Print | 36 | Eyepiece | Print | 61 | Heat cutout | Buy |
| 12 | Motor pulley, 20 teeth | Print | 37 | Eyepiece lens | Buy | 62 | Circuit board | Buy |
| 13 | Shutter shaft, 4 × 26 mm steel pin | Buy | 38 | Eyecup | Print | 63 | Main fuse in its holder | Buy |
| 14 | Beam splitter cube | Buy | 39 | Arm spring | Buy | 64 | Film light's converter | Buy |
| 15 | Focusing screen, frosted acrylic | Buy | 40 | Upper roller arm | Print | 65 | Eyepiece felt ring | Buy |
| 16 | Finder mirror | Buy | 41 | Lower roller arm | Print | 66 | Electronics cover | Print |
| 17 | Optics block | Print | 42 | Film rollers ×2 | Print | 67 | Cover screws, M3 × 6 mm countersunk ×2 | Buy |
| 18 | Optics block screws, M3 × 6 mm button head ×2 | Buy | 43 | Film gate | Print | 68 | Speed potentiometer | Buy |
| 19 | Shutter position sensor | Buy | 44 | Gate screws, M3 × 6 mm button head ×4 | Buy | 69 | Potentiometer's nut | Buy |
| 20 | Front housing | Print | 45 | Pressure pad | Print | 70 | Speed dial | Print |
| 21 | Shutter and crank | Print | 46 | Pad springs ×2 | Buy | 71 | Record button | Buy |
| 22 | Timing magnet, 3 × 1 mm | Buy | 47 | Pad bridge | Print | 72 | Power switch | Buy |
| 23 | Claw bearing, 6700 | Buy | 48 | Pad pull tab | Print | 73 | Film light button | Buy |
| 24 | Claw arm | Print | 49 | Pad bridge screws, M2 × 8 mm button head ×2 | Buy |  | |  |
| 25 | Claw tooth, 1 × 4 mm steel pin | Buy | 50 | Supply spool spindle | Print |  | |  |

</details>
<!-- /CALLOUTS -->

![Exploded view from the other side](docs/images/exploded-rear.jpg)

More close-ups are in [Exploded views](docs/exploded-views.md).

## Build it

1. **[Safety](docs/safety.md).** What can hurt you, and what hasn't been tested.
2. **[Shopping list](docs/shopping-list.md).** Every bought part, with specifications and where to find it.
3. **[Printing](docs/printing.md).** Files and settings for every printed part.
4. **[Build guide](docs/build-guide.md).** All 53 steps, with pictures, from the first magnet to the first roll.
5. **[Wiring](docs/wiring.md).** Diagrams for power and signals.
6. **[Motor program](firmware/README.md).** One file to drag onto the board.
7. **[Using the camera](docs/using-the-camera.md).** Loading, filming and bench mode.

Curious about the insides? Read [How it works](docs/how-it-works.md).

You should be comfortable with soldering, a multimeter and fitting small parts. It isn't a first electronics project.

## What's in here

| Folder | What it holds |
|---|---|
| [`docs`](docs) | The guides, the pictures and the [video](docs/video) |
| [`hardware/print`](hardware/print) | STL files, turned the way they print, and 3MF plates with settings |
| [`hardware/cad`](hardware/cad) | STEP files, to change in any CAD program |
| [`hardware/source`](hardware/source) | The design's own source |
| [`firmware`](firmware) | The motor program, ready to load, with its source and tests |

## Status

**Version 0.1: designed, not built.** Next comes a first build, and everything that it will teach us. [Contributing](CONTRIBUTING.md) lists the open questions.

## License

This project is **open source and share-alike**. You can use, change, make and sell all of it. If you share or sell a changed version, you have to share your changes under the same license.

| Part | License |
|---|---|
| Hardware, in `hardware` | [CERN-OHL-S-2.0](hardware/LICENSE) |
| Motor program, in `firmware` | [GPL-3.0-or-later](firmware/LICENSE) |
| Guides, pictures and everything else | [CC BY-SA 4.0](docs/LICENSE) |

A few firmware files come from Raspberry Pi, under their [own license](THIRD_PARTY.md). There is no warranty.

Designed by [imtracehi](https://github.com/imtracehi), with Claude.
