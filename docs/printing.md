# Printing

The camera has **28 different printed parts**, 29 pieces in all. They were laid out for a bed of 180 × 180 mm, so a small printer such as a Bambu Lab A1 mini has room for every one.

> [!IMPORTANT]
> **Buy and measure your parts first.** The film body, electronics cover, film door, eyepiece and spindles are sized around parts you buy. The [build guide](build-guide.md#before-you-print-measure-your-parts) lists what to measure. Print the big parts last.

## Files

- **[`hardware/print`](../hardware/print):** an STL file for each part, turned the way it should print, and 3MF plates that already carry the walls, infill and layer heights below.
- **[`hardware/cad`](../hardware/cad):** STEP files, to change a size in any CAD program.

## Material

- Use **PETG, ASA or ABS** for everything except the soft eyecup, which is TPU. PLA softens too easily near the motor and in a hot car.
- **Shell parts must be opaque.** Hold a scrap up to a bright flashlight: if light gets through 2 mm of it, paint the inside black, or pick another filament.
- About **520 g of PETG and 5 g of TPU**, without supports or waste.
- The big shell parts carry load and keep light out, so keep the walls and infill as listed.

## Settings

| Part | Qty | Material | Color | Walls | Infill | Layer | Supports | Size as printed, mm | Filament |
|---|---|---|---|---|---|---|---|---|---|
| [Front housing](../hardware/print/front_housing.stl) | 1 | PETG | silver | 4 | 25% | 0.2 mm | No | 162 × 97.8 × 12.9 | 45 g |
| [Front plate with C-mount](../hardware/print/front_plate.stl) | 1 | PETG | cream | 5 | 60% | 0.1 mm | Yes | 118.3 × 94.3 × 7.2 | 49 g |
| [Turbine bezel](../hardware/print/turbine_bezel.stl) | 1 | PETG | red, silver | 4 | 100% | 0.12 mm | No | 74.8 × 74.8 × 5.8 | 13 g |
| [Film body](../hardware/print/film_body.stl) | 1 | PETG | cream | 5 | 100% | 0.2 mm | Yes | 128.5 × 98.1 × 93.2 | 203 g |
| [Electronics cover](../hardware/print/electronics_cover.stl) | 1 | PETG | teal, cream | 4 | 25% | 0.2 mm | Yes | 124.4 × 36.5 × 83.2 | 51 g |
| [Film door](../hardware/print/film_door.stl) | 1 | PETG | teal, cream | 4 | 12% | 0.2 mm | Yes | 124 × 36.6 × 87.7 | 90 g |
| [Door latch key](../hardware/print/door_latch_key.stl) | 1 | PETG | red | 4 | 60% | 0.12 mm | Yes | 20.6 × 20.6 × 15.4 | 2 g |
| [Door latch hook](../hardware/print/door_latch_hook.stl) | 1 | PETG | red | 5 | 100% | 0.16 mm | No | 36 × 16.7 × 8 | 3 g |
| [Film gate](../hardware/print/film_gate.stl) | 1 | PETG | black | 5 | 100% | 0.1 mm | Yes | 60.8 × 26.7 × 11.7 | 6 g |
| [Shutter and crank](../hardware/print/shutter.stl) | 1 | PETG | black | 5 | 100% | 0.12 mm | Yes | 61.9 × 51 × 12.4 | 4 g |
| [Claw arm](../hardware/print/claw_arm.stl) | 1 | PETG | red | 5 | 100% | 0.12 mm | Yes | 29.4 × 17.2 × 4.5 | 1 g |
| [Shutter pulley, 20 teeth](../hardware/print/shutter_pulley.stl) | 1 | PETG | red | 5 | 100% | 0.1 mm | No | 15 × 15 × 7.2 | 1 g |
| [Motor pulley, 20 teeth](../hardware/print/motor_pulley.stl) | 1 | PETG | red | 5 | 100% | 0.1 mm | No | 15 × 15 × 10.1 | 2 g |
| [Pad bridge](../hardware/print/pad_bridge.stl) | 1 | PETG | red | 4 | 100% | 0.2 mm | No | 20.8 × 12.8 × 4.2 | 1 g |
| [Pressure pad](../hardware/print/pressure_pad.stl) | 1 | PETG | black | 4 | 100% | 0.1 mm | Yes | 18 × 16.6 × 10 | 1 g |
| [Pad pull tab](../hardware/print/pad_pull_tab.stl) | 1 | PETG | red | 4 | 100% | 0.2 mm | No | 15 × 6 × 5.9 | 1 g |
| [Lower roller arm](../hardware/print/roller_arm_low.stl) | 1 | PETG | red | 4 | 100% | 0.2 mm | No | 17.5 × 11.9 × 2.2 | 1 g |
| [Upper roller arm](../hardware/print/roller_arm_high.stl) | 1 | PETG | red | 4 | 100% | 0.2 mm | No | 17.5 × 11.9 × 2.2 | 1 g |
| [Film roller](../hardware/print/film_roller.stl) | 2 | PETG | black | 4 | 100% | 0.12 mm | No | 13 × 13 × 16.3 | 6 g |
| [Supply spool spindle](../hardware/print/supply_spindle.stl) | 1 | PETG | red | 5 | 100% | 0.2 mm | No | 14 × 14 × 13 | 1 g |
| [Take-up spool spindle](../hardware/print/takeup_spindle.stl) | 1 | PETG | red | 5 | 100% | 0.2 mm | No | 14 × 14 × 15.5 | 2 g |
| [Optics block](../hardware/print/optics_block.stl) | 1 | PETG | black | 4 | 100% | 0.12 mm | Yes | 49.2 × 30.4 × 9.6 | 4 g |
| [Finder tube](../hardware/print/finder_tube.stl) | 1 | PETG | black | 4 | 30% | 0.2 mm | No | 28 × 28 × 72.9 | 11 g |
| [Eyepiece](../hardware/print/eyepiece.stl) | 1 | PETG | black | 4 | 30% | 0.2 mm | No | 30 × 30 × 44.5 | 10 g |
| [Eyecup](../hardware/print/eyecup.stl) | 1 | TPU | red | 3 | 15% | 0.2 mm | No | 39 × 39 × 23.4 | 5 g |
| [Dial](../hardware/print/speed_dial.stl) | 1 | PETG | red | 4 | 60% | 0.12 mm | No | 20.6 × 20.7 × 13.6 | 4 g |
| [Light panel](../hardware/print/light_panel.stl) | 1 | PETG | white | 4 | 100% | 0.2 mm | No | 47.5 × 32.7 × 1 | 2 g |
| [Light lens](../hardware/print/light_lens.stl) | 1 | PETG | natural, or milky white | 3 | 100% | 0.16 mm | No | 53.5 × 37.3 × 11.2 | 5 g |

Weights are estimates. Some parts need more than taking off the bed, such as a color change, paint or polishing: see [Print and prepare the parts](build-guide.md#print-and-prepare-the-parts).

## Plates

| File | Bed |
|---|---|
| [`plate-1-petg.3mf`](../hardware/print/plates-180mm-bed/plate-1-petg.3mf) | 180 × 180 mm, such as a Bambu Lab A1 mini |
| [`plate-2-petg.3mf`](../hardware/print/plates-180mm-bed/plate-2-petg.3mf) | 180 × 180 mm, such as a Bambu Lab A1 mini |
| [`plate-3-petg.3mf`](../hardware/print/plates-180mm-bed/plate-3-petg.3mf) | 180 × 180 mm, such as a Bambu Lab A1 mini |
| [`plate-4-petg.3mf`](../hardware/print/plates-180mm-bed/plate-4-petg.3mf) | 180 × 180 mm, such as a Bambu Lab A1 mini |
| [`plate-5-tpu.3mf`](../hardware/print/plates-180mm-bed/plate-5-tpu.3mf) | 180 × 180 mm, such as a Bambu Lab A1 mini |
| [`plate-1-petg.3mf`](../hardware/print/plates-256mm-bed/plate-1-petg.3mf) | 256 × 256 mm, or larger |
| [`plate-2-petg.3mf`](../hardware/print/plates-256mm-bed/plate-2-petg.3mf) | 256 × 256 mm, or larger |
| [`plate-3-tpu.3mf`](../hardware/print/plates-256mm-bed/plate-3-tpu.3mf) | 256 × 256 mm, or larger |

Check the colors, supports and filament in your slicer before you print. Some slicers ignore part of what a 3MF file says.

**Set these yourself.** The 3MF files don't carry them:

- **Turbine bezel:** change from red to silver at 1.44 mm.
- **Electronics cover and film door:** change from teal to cream at 70.4 mm.
- **Film door:** add a brim.
