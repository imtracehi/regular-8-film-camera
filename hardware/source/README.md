# Design source

The camera was designed in Partdown, a text-based CAD language used by Claude's 3D Builds. Each `.part.txt` file in [`project`](project) is one part, `main.asm.txt` puts them together, and `build_it.tab.txt` holds the build steps.

Most people will want the [STEP files](../cad) instead, which open in any CAD program. The source is here because it's where the design is easiest to read: every size has a name, and every feature has a note that says why it's there.

These are the sizes you're most likely to change, to fit the parts you bought:

| Size | File | Drawn as |
|---|---|---|
| `hole_d` | `spindle.part.txt` | 8 mm, the hole in your film spool |
| `mount_wide`, `mount_long` | `body.part.txt` | 43.4 and 69.5 mm, between the battery plate's screws |
| `fuse_d` | `body.part.txt` | 12 mm, the fuse holder |
| `cutout_wide`, `cutout_thick` | `body.part.txt` | 8.2 and 4 mm, the heat cutout |
| `switch_long`, `switch_wide` | `cover.part.txt` | 13.5 and 8.8 mm, the power switch's opening |
| `felt` | `door.part.txt`, `cover.part.txt` | 1 mm, the thickness of your felt |
