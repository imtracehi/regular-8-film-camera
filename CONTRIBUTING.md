# Contributing

Nobody has built this camera yet, so the most useful thing you can do is **build part of it and say what happened**. You don't need to finish it.

## Especially welcome

- Photos and notes from a build, including the parts that didn't fit.
- Real measurements of the Dolgin battery plate, the buttons, the switch and the heat cutout.
- Whether the film motor really keeps up at 30 fps, and how warm it gets.
- Light leak tests, and scans of real film for steadiness and frame spacing.
- Replacements for parts that are hard to buy in your country.
- A circuit board to take the place of the prototype board.

## How to send a change

1. Open an issue first if it's more than a small fix.
2. For a printed part, change its source in `hardware/source` or its STEP file in `hardware/cad`, and send new STL and STEP files with it.
3. For the program, run the tests in `firmware/test`, and say what you ran on real hardware.
4. For wiring, update the diagrams too, and explain what each protection does after your change.

**Safety problems come first.** If you find something that could hurt someone or start a fire, open an issue with "Safety" at the start of its title.

What you contribute is shared under the same license as the part you change.
