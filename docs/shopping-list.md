# Shopping list

Everything for one camera, apart from the [printed parts](printing.md). **Buy these before you print**, because several prints are sized to fit them.

- Prices were seen in December 2026, in US dollars, before tax and shipping. They will change. A dash means that no price was looked up.
- The parts with a price add up to about **$310** with the take-up spool, but without a lens, film, battery or charger. Screws, the unpriced boards and filament come on top.
- Links are to shops where the part was found, not endorsements. Any part with the same specification should do.
- You don’t need any custom circuit board: it’s all small ready-made modules on a prototype board.

## Film, lens and power

You choose these. The camera takes any C-mount lens whose rear glass sticks out no more than 2.5 mm past the flat shoulder, and any Sony NP-F battery.

| Qty | Part | What to look for | Where | Price seen |
|---|---|---|---|---|
| 1 | C-mount lens | About 10 to 15 mm for a normal view, 5 to 8 mm for wide. Check the rear glass before you buy | Seen: Fujinon 12.5 mm, $146.95, or a used Computar 12 mm, $92.95 | – |
| 1 | Double 8 (Regular 8) film | 25 ft or 10 m on a camera spool. **Not** Super 8, and not Double Super 8 | [Fomapan R100, 10 m](https://www.bhphotovideo.com/c/product/927375-REG/foma_411801_fomapan_r100_2x_standard.html) | $32.99 |
| 1 | Empty 25 ft Double 8 camera spool | The take-up spool, 50.8 mm across | [Film Photography Project](https://filmphotographystore.com/products/regular-8-film-25-foot-camera-take-up-spool) | $10.99 |
| 1 | Sony NP-F battery, 7.2 V | NP-F550, F750 or F970, up to 60 mm tall, from a maker you trust | Any | – |
| 1 | NP-F battery charger | The camera can’t charge the battery | Any | – |

## Electronics

| Qty | Part | What to look for | Where | Price seen |
|---|---|---|---|---|
| 1 | Battery plate | Dolgin Engineering PL-SON-U, for Sony L-series | [B&H](https://www.bhphotovideo.com/c/product/1255796-REG/dolgin_engineering_pl_son_u_universal_charger_battery_plate.html) | $21.95 |
| 1 | Film motor | NEMA 8 stepper, StepperOnline 8HS11-0204S: 20 × 20 × 28 mm, 1.8°, 0.2 A | [StepperOnline](https://www.omc-stepperonline.com/nema-8-bipolar-1-8deg-1-6ncm-2-3oz-in-0-2a-4-8v-20x20x28mm-4-wires.html) | $15.98 |
| 1 | Take-up motor | 75:1 micro metal gearmotor LP, 6 V, 180 rpm, 3 mm D shaft | [Pololu 2360](https://www.pololu.com/product/2360) | $23.95 |
| 1 | Computer board | Waveshare RP2040-Zero, 18 × 23.5 mm | [Waveshare](https://www.waveshare.com/product/rp2040-zero.htm) | about $5 |
| 1 | Film motor driver | TMC2209 module, 15 × 20 mm, with pins and heat sink, sense resistors marked R110 | Any | about $10 |
| 1 | Take-up motor driver | DRV8833 dual motor driver carrier | [Pololu 2130](https://www.pololu.com/product/2130) | – |
| 1 | 5 V converter | Step-down, 0.5 A, Pololu D24V5F5 | [Pololu 2843](https://www.pololu.com/product/2843) | – |
| 1 | 24 V converter | Step-up, Pololu U3V9F24 | [Pololu 5588](https://www.pololu.com/product/5588) | – |
| 1 | 12 V converter | Step-up, Pololu U3V9F12, for the film light | [Pololu 5585](https://www.pololu.com/product/5585) | about $4.50 |
| 1 | Shutter sensor | Hall switch DRV5023 in a TO-92 package, or A3144. **Not** the DRV5023FI, which works backward | Any | about $0.50 |
| 1 | Heat cutout | KSD9700 thermal switch, **60 °C, normally closed (NC)**, 5 A, plastic or sleeved, about 21 × 8.2 × 4 mm | Search “KSD9700 60C NC” | – |
| 3 | Fuses | 1.25 A slow-blow, 5 × 20 mm (T1.25A), such as Bel 5HT 1.25-R. One and two spares. Never fit a bigger one | Any | about $0.76 each |
| 1 | Fuse holder | Inline, round, for 5 × 20 mm fuses, about 12 mm across | Any | – |
| 1 | Resettable fuse, take-up | PTC, 0.1 A hold, 0.2 A trip, such as Bourns MF-R010 or Bel 0ZRR0010FF1E | Any | about $0.44 |
| 1 | Resettable fuse, light | PTC, 0.2 A hold, 0.4 A trip | Any | – |
| 1 | Diode | 1N5817 Schottky. A 1N5819 will do | Any | under $1 |
| 3 | Resistors | 10 kΩ, 1/4 W | Any | – |
| 1 | Capacitor | 100 µF, 35 V, 6.3 mm across | Any | – |
| 1 | Power switch | Snap-in rocker, 10 × 15 mm, on-off, marked I and O, 3 A or more | Sold in packs | about $6 for ten |
| 1 | Record button | PBS-33B: red, momentary, normally open, 12 mm hole, rim up to 18 mm | Sold in packs | about $10 for six |
| 1 | Light button | PBS-33A: white, latching, 12 mm hole, rim up to 18 mm, 3 A | Any | about $6 |
| 1 | Speed dial’s potentiometer | Alpha 9 mm, 10 k linear, center click, M7 bushing, 1/4 inch shaft 15 mm long | Any | – |
| 1 | LED strip | COB, 12 V, 6000 K, CRI 90 or more, 8 mm wide, **no more than 7.5 W a meter**, cut marks every 10 mm. You need 11 cm | Sold by the roll | about $19 |
| 1 | Prototype board | Double-sided, 30 × 70 mm | Any | – |
| 1 | Polarized plug pair | Rated 3 A or more, one half shrouded | Any | – |
| – | Wire and heat-shrink | Silicone wire in 22 and 26 AWG, and a mixed pack of heat-shrink | Any | – |
| 1 roll | Polyimide (Kapton) tape | 20 mm wide | Any | about $4 |

## Optics for the finder

| Qty | Part | What to look for | Where | Price seen |
|---|---|---|---|---|
| 1 | Beam splitter cube | 10 × 10 × 10 mm, 50:50, visible light, coated | [Surplus Shed, or Edmund Optics’ 10 mm 50R/50T cube](https://www.edmundoptics.com/p/10mm-50r50t-standard-cube-beamsplitter/2441/) | about $19 surplus |
| 1 | First-surface mirror | 12.7 × 12.7 × 1.6 mm | [Edmund Optics 69-244](https://www.edmundoptics.com/p/127-x-127mm-4-6lambda-mirror/23578/) | $19.00 |
| 1 | Relay lens | Achromat, 12.5 mm across, 20 mm focal length | [Edmund Optics 32-309](https://www.edmundoptics.com/p/125mm-dia-x-20mm-fl-mgfsub2sub-coated-achromatic-doublet-lens/2279/) | $86.00 |
| 1 | Eyepiece lens | Double-convex, 25 mm across, 25 mm focal length | [Edmund Optics 32-489](https://www.edmundoptics.com/p/25mm-dia-x-25mm-fl-uncoated-double-convex-lens/2374/) | $36.50 |
| 1 | Frosted screen | 1 mm clear acrylic, cut to 12 × 8.4 mm and frosted on 600 grit paper | Any | – |
| 1 | Eyepiece cap | Black vinyl push-on cap, 1 1/2 inch inside | Any | – |

## Moving parts

| Qty | Part | What to look for | Where | Price seen |
|---|---|---|---|---|
| 1 | Timing belt | GT2, closed loop, 110 mm (55 teeth), 6 mm wide | Any | about $3 |
| 1 | Claw bearing | 6700-2RS, 10 × 15 × 4 mm | Any | – |
| 2 | Shutter bearings | MR84, 4 × 8 × 3 mm. They also come 2 mm thick, so get two alike | Any | – |
| 1 | Shutter shaft | Steel dowel pin, 4 × 26 mm | Any | – |
| 1 | Claw tooth | Steel dowel pin, 1 × 4 mm | Any | – |
| 1 | Shutter magnet | Neodymium disc, 3 × 1 mm | Any | – |
| 2 | Pressure pad springs | Compression, 4.4 mm outside, about 4.4 mm long when fitted, 0.3 mm wire. Must be soft | Any | – |
| 1 | Roller arm spring | Compression, 4.4 mm outside, about 12.6 mm long when fitted, 0.4 mm wire | Any | – |

## Screws and inserts

Stainless steel, with hex sockets, except where noted.

| Qty | Part | What to look for | Where | Price seen |
|---|---|---|---|---|
| 12 | M3 × 6 mm button head | 4 gate, 4 battery mount, 2 optics block, 2 finder tube | Any | – |
| 2 | M3 × 18 mm button head | Film rollers | Any | – |
| 1 | M3 × 40 mm button head | Door hinge | Any | – |
| 2 | M2 × 8 mm button head | Pressure pad bridge | Any | – |
| 2 | M3 × 6 mm countersunk | Electronics cover | Any | – |
| 2 | M3 × 10 mm countersunk | Roller arms | Any | – |
| 5 | M3 × 16 mm countersunk | 4 front plate, 1 door latch | Any | – |
| 4 | M2 × 4 mm countersunk | Film motor | Any | – |
| 2 | M1.6 × 4 mm countersunk | Take-up motor | Any | – |
| 4 | M2 × 5 mm pan head | Circuit board | Any | – |
| 4 | M3 × 3 mm grub screws | Shutter, both pulleys, dial | Any | – |
| 1 | M3 × 10 mm pan head, **white nylon** | Film light | Any | – |
| 2 | M3 nuts | Roller arms | Any | – |
| 8 | M3 heat-set inserts, 4 mm long | For 4.1 mm holes. Six and two spares | Any | about $6 for 50 |
| 1 | 1/4-20 T-nut | 3/4 inch flange, 5/16 inch barrel, steel. The tripod mount | Any | – |

## Glue, felt and paint

| Qty | Part | What to look for | Where | Price seen |
|---|---|---|---|---|
| 1 sheet | Black self-adhesive felt, 1 mm thick | Door, eyepiece, battery mount and wires. Measure it: the grooves depend on it | Any | – |
| – | Matte black spray paint, black cloth tape | For the insides and the tripod nut | Any | – |
| – | Two-part epoxy, plastic glue, nail varnish | The varnish locks small nuts. Threadlocker can crack plastic | Any | – |
| – | Cream acrylic paint | For the engraving, if you like it | Any | – |
| – | 1 mm foam tape, small cable ties, frosted tape | The frosted tape is for the focus test | Any | – |
| – | Dry PTFE lubricant or light plastic-safe grease |  | Any | – |
| – | Lint-free gloves, lens tissue |  | Any | – |

## The parts that are harder to find

- **M1.6 × 4 mm screws** mostly come in big overseas packs or small-screw assortments.
- **The 60 °C heat cutout** must be 60 °C and normally closed. Don't swap in a 70 °C one: that's too close to where the plastic softens.
- **Frosted 1 mm sheet** is rare, so the build guide shows how to frost clear acrylic yourself.
- **The relay lens** is the most expensive part. Any 12.5 mm achromat with a 20 mm focal length should work.

## Tools

See the list at the top of the [build guide](build-guide.md).
