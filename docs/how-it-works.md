# How it works

![Cutaway of the camera](images/cutaway.jpg)

## The film

Regular 8, also sold as Double 8, is 16 mm film that goes through the camera twice. The first pass exposes one half of its width. Then you swap the two spools, and the second pass exposes the other half. The lab slits it down the middle.

| Film speed | Shutter | 25 ft spool, one side | 10 m spool, one side |
|---|---|---|---|
| 18 fps | 1/36 s | about 1 min 50 s | about 2 min 25 s |
| 24 fps | 1/48 s | about 1 min 25 s | about 1 min 50 s |
| 30 fps | 1/60 s | about 1 min 5 s | about 1 min 25 s |

Times count every frame on the spool, so take off a little for the leader at each end.

## The movement

One stepper motor turns the shutter through a toothed belt, one turn for each frame. The shutter is a half disc, open for 180° and closed for 180°.

A leaning crank on the back of the shutter works the claw. While the shutter is closed, the claw's tooth pokes through a hole in the film, pulls it down one frame of 3.81 mm, and slips back out. While the shutter is open, the film stands still. Two sprung rails hold it flat.

A second small motor turns the lower spool, and pulls gently to wind up the film.

## The finder

It's purely optical. A glass cube behind the lens sends half of the light to the film, and half sideways through a frosted screen to a mirror, a relay lens and the eyepiece. So you see through the lens itself, with no electronics. It costs about **one stop** of light, so meter for half of your film's speed.

## The program

The [firmware](../firmware) keeps the film speed with a hardware timer. The processor's clock is set to 72 MHz, because that divides exactly into the step rates for 18, 24 and 30 fps. The rest of the program can't disturb it.

- **Shutter position:** a magnet on the shutter passes a sensor once a turn. The program uses it to stop with the shutter closed, and to notice at once if the motor stalls.
- **Even pull on the film:** a full spool turns more slowly than an empty one, and needs more torque for the same pull. Ten milliseconds at a time, the program lets the take-up motor coast for a moment and reads its voltage as a generator. That gives the spool's speed, and so the size of the roll.
- **Watchdog:** if the program hangs, the board resets within half a second, and a resistor holds the film motor off.

## Focus

A C-mount lens expects its image 17.526 mm behind the mount. The glass cube pushes the image back by about a third of its own length, so the mount stands that much further forward. It's drawn a touch short, so every lens can reach infinity, and you set it with paper rings.
