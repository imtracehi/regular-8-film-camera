# Build guide

This is the complete build, in order: measure, print, prepare, assemble, wire, test, shoot. Read it through once before you start.

> [!WARNING]
> **Nobody has built this camera yet.** It has been checked in CAD, in simulation and on paper, and never on a bench. Expect to adjust fits. Read [Safety](safety.md) first, and have someone who knows electronics check your wiring before a battery goes near it.

**You need:** the parts in the [shopping list](shopping-list.md), the [printed parts](printing.md), and these tools:

- 3D printer
- Soldering iron, with an insert tip
- Multimeter
- L-shaped hex keys, 1.5, 2 and 2.5 mm
- Small screwdrivers
- Calipers
- Drill, with 1.6, 2.7, 3.4 mm and countersink bits
- Wire cutters and strippers
- Sandpaper, 600, 1000 and 2000 grit
- Magnifier and a small inspection mirror
- Small adjustable wrench
- Hair dryer
- Three AA batteries and three clip leads, to test the sensor
- Computer, and a USB-C cable that carries data

**About the pictures.** Each one shows the step in the CAD model. The colored wires only sketch where wires run, so **wire from the [diagrams](wiring.md) and the text, never from the pictures**. The insides are shown unpainted, though you paint them black. In some wiring steps the cover is left out, so its switches seem to float.

**Which side is which**

- **Front:** the lens. **Back:** the eyepiece and the camera's tail.
- **Door side:** where the film goes in, behind the hinged door. It's on your left when you look through the finder.
- **Electronics side:** the right side, under the cover with the dial, the buttons and the power switch.

## Contents

- [Before you print: measure your parts](#before-you-print-measure-your-parts)
- [Print and prepare the parts](#print-and-prepare-the-parts)
- [Part 1: Prepare the small assemblies](#part-1-prepare-the-small-assemblies) (steps 1 to 3)
- [Part 2: Fit out the film body](#part-2-fit-out-the-film-body) (steps 4 to 15)
- [Part 3: Build the movement](#part-3-build-the-movement) (steps 16 to 20)
- [Part 4: Optics and film light](#part-4-optics-and-film-light) (steps 21 to 24)
- [Part 5: Join the front](#part-5-join-the-front) (steps 25 to 29)
- [Part 6: Wire it](#part-6-wire-it) (steps 30 to 35)
- [Part 7: First power, program and bench tests](#part-7-first-power-program-and-bench-tests) (steps 36 to 42)
- [Part 8: Close it up](#part-8-close-it-up) (steps 43 to 47)
- [Part 9: Focus, film and first roll](#part-9-focus-film-and-first-roll) (steps 48 to 53)

## Before you print: measure your parts

The prints are drawn around parts you buy, so buy those first and measure them. Where a size differs, change the named setting in [`hardware/source`](../hardware/source), or edit the STEP file, before you print.

### Check the back of your lens

- Measure from the lens's flat shoulder to its rear glass.
- The glass must not stick out more than 2.5 mm, or it would touch the prism.
- The threaded ring may be up to 3.8 mm long.

### Measure your film spool

- Measure the hole and the flange.
- The spindles are drawn for an 8 mm hole, and the spools for a 50.8 mm flange.
- If yours differ, set those sizes first.

### Measure the battery mount

- The deck is drawn for four screws 43.4 mm apart side to side, and 69.5 mm front to back. They were measured off a photo, and the holes have 0.7 mm to spare all round.
- Measure between the brass threads in the bottom of yours. If they differ by more than half a millimeter, set those two sizes before you print.
- Try an M3 screw in one of the threads by hand. If it binds, the thread is the American 4-40, so buy four 4-40 × 1/4 inch button head screws instead.
- Each of its wires may be up to 2.6 mm thick.

### Measure the switch, buttons, fuse and cutout

- The power switch snaps into a 13.5 × 8.8 mm opening.
- Both buttons go in 12.2 mm holes, with 24 mm of room behind them. The seats round them are 18.6 mm across.
- The clip inside the roof takes a round fuse holder 12 mm across.
- The pocket under the film motor takes a heat cutout 8.2 mm wide and 4 mm thick, with its sleeve on.
- If yours differ, set those sizes before you print.

### Measure the felt

- The grooves in the door and round the eyepiece are drawn for felt 1 mm thick.
- If yours is thicker or thinner, set that size in both the door and the cover before you print.

### Measure the film light's parts

- The strip should be marked 12 V, with a cut mark every 10 mm. It may be up to 8.2 mm wide and 1.7 mm thick.
- It should take no more than 7.5 W a meter. A stronger one could get too hot for the plastic.
- The converter has room for about 14 × 9 × 3 mm, with its small fuse at one end.

## Print and prepare the parts

Print settings for every part are in [Printing](printing.md). These are the parts that need more than taking off the bed.

### Print the turbine bezel in two colors

- Flat side down, at 0.12 mm layers, with no supports.
- Start in red. Set a pause or a filament change at 1.44 mm, and carry on in silver for the blades and the lip.

### Print the film body

- Front face down, with supports, and solid as set in the file. It carries the tripod.
- The battery deck prints standing up with it.
- Use opaque filament, since light must not get through the walls.

### Clear and drill the small holes

- Pick out every scrap of support.
- Run a 1.6 mm bit through the two take-up motor holes, and check that an M1.6 head sits flush in its sink.
- Push a battery wire down through the small post under the deck. Smooth both of its ends with fine sandpaper, so nothing can cut the wires.

### Paint the insides matte black

- Mask the insert holes and the outside.
- Two thin coats in the film chamber, on the front face, and over the small bent hood on the other side.
- Poke a wire through the hood first. It must stay clear.

### Melt in the threaded inserts

- Six M3: four in front, and two in the pair of cover tabs.
- Push each in flush and straight at about 240 °C, and let it cool.

### Print the front housing

- Flat back down, with the hub pointing up. It needs no supports.
- Push a wire into the light's narrow tunnel, beside the hub's opening. It should come out of the flat back.

### Paint the inside matte black

- Paint the back face too. Keep paint out of the bearing seat and the hub.

### Print the front plate

- Flat back down, at 0.1 mm layers, so the lens thread comes out clean.

### Paint its back matte black

- Mask the bearing seat and the thread.

### Print the electronics cover

- Standing on its front edge, with supports inside.
- For the cream tail, set a pause or a filament change at 70.4 mm in your slicer. The ring round the tail hides the join.
- Clear the holes for the dial, both buttons and the eyepiece.
- Pick the support out of the groove inside the eyepiece's sleeve, and out of the long groove along the top edge.

### Fill the engraving with cream

- Brush cream paint into the star, streaks and lettering. Wipe the surface clean at once with a damp cloth.

### Print the film door

- Standing on its front edge, with a brim. Change to cream at 70.4 mm here too.
- Clear any support out of the hinge, the round well and the slot in the front edge.
- Its groove for the felt must be clean and even all the way round.

### Fill the lines and words with cream

- Brush cream paint into the two reels, the film line, OPEN and SHUT. Wipe the surface clean at once.

### Paint the inside matte black

- Two thin coats, over the rim as well. Keep the groove for the felt free of paint, so the felt sticks.

### Print the gate and pressure pad

- 0.1 mm layers, solid, in black.

### Polish the film rails

- Rub them on 1000, then 2000 grit laid flat on glass, until they shine.
- Take off as little as you can. A burr here scratches the whole roll.

### Print the light's milky lens

- In clear filament, solid, standing on its open side like a bowl upside down, with no supports.
- The inside may come out rough. That's fine: it helps to spread the light. If the very middle sags, add supports inside.
- It comes out milky, and that's what you want.

## Part 1: Prepare the small assemblies

Magnet, pressure pad and gate. All of this is bench work, with no wiring yet.

### Step 1: Glue the magnet in the shutter

![Step 1: Glue the magnet in the shutter](images/steps/01-glue-the-magnet-in-the-shutter.jpg)

- Find out first which side of the magnet trips the sensor. The sensor needs power for that.
- Hold the sensor with its marked face toward you and its legs down. Join three AA batteries in a row (4.5 V) with clip leads: plus to the left leg, minus to the middle one.
- Set the meter to beep, with its red probe on the right leg and its black one on the middle leg. Bring one side of the magnet up to the marked face, then the other. The side that makes it beep, or makes the reading drop, must point out.
- Mark that side with a pen, and glue the magnet in.
- It tells the camera where the shutter is, so it can park closed.

### Step 2: Spring the pressure pad

![Step 2: Spring the pressure pad](images/steps/02-spring-the-pressure-pad.jpg)

- Drop a small spring in each pocket of the red bridge, then push the pad's pins through.
- Glue the pull tab on the pin tips. Keep glue off the bridge: the pad must still move 1 mm and spring back.

### Step 3: Screw the pad bridge to the gate

![Step 3: Screw the pad bridge to the gate](images/steps/03-screw-the-pad-bridge-to-the-gate.jpg)

- Two M2 × 8 mm screws. They cut their own thread, so stop when they're snug.
- Pull the tab: the pad should lift clear of the rails and close again by itself.

## Part 2: Fit out the film body

The body carries everything else, so its parts go in first. **Keep every battery away from the camera until Part 7.**

### Step 4: Seat the tripod T-nut

![Step 4: Seat the tripod T-nut](images/steps/04-seat-the-tripod-t-nut.jpg)

- It drops into the round seat in the floor, barrel down.
- Press its prongs in with a warm soldering iron, with a window open. Do this before any glue goes near it, since hot epoxy gives off harmful fumes.
- When it's cold, run a little epoxy round the rim of its flange.
- When the glue has set, cover it with a square of black tape, so no light comes up its thread.

### Step 5: Screw on the battery mount

![Step 5: Screw on the battery mount](images/steps/05-screw-on-the-battery-mount.jpg)

- Keep every battery well away from the mount until its fuse is in, much later on.
- Cut the plug off its two wires, one wire at a time. Slide a long piece of thin heat-shrink over the red one, right up into the mount, and shrink it. Tape over each bare end.
- Stick a 16 mm square of black felt on the deck, over the hole for the wires. Cut two small slits in it, and push the wires down through them and the post, red and black side by side.
- Set the mount down with its contacts toward the lens. Look in from the side: no wire may lie under its rim or a corner post.
- Four M3 × 6 mm button head screws go up from below. Do it now, while nothing is in the way. The mount hides the hole, and the felt closes it.

### Step 6: Screw the gate into the film body

![Step 6: Screw the gate into the film body](images/steps/06-screw-the-gate-into-the-film-body.jpg)

- Slide it in through the door opening, then forward into its window.
- Four M3 × 6 mm screws. Use the short arm of a 2 mm hex key.

### Step 7: Fit the take-up motor

![Step 7: Fit the take-up motor](images/steps/07-fit-the-take-up-motor.jpg)

- It goes on the electronics side, with its shaft through the wall.
- Two M1.6 × 4 mm screws from inside the film chamber. Their heads must sit flush in their sinks.

### Step 8: Put the rollers on their arms

![Step 8: Put the rollers on their arms](images/steps/08-put-the-rollers-on-their-arms.jpg)

- One M3 × 18 mm screw through each roller into its arm.
- Back it off a quarter turn, so the roller spins with a flick.

### Step 9: Pivot the arms in the film body

![Step 9: Pivot the arms in the film body](images/steps/09-pivot-the-arms-in-the-film-body.jpg)

- Sink the arm holes, so an M3 × 10 mm countersunk head sits flush.
- Screw through arm and wall into a nut on the far side. Leave the arm just free, and lock the nut with nail varnish.
- Squeeze the spring in over the two small pegs that face each other, so it pushes the rollers apart.

### Step 10: Fit the two spindles

![Step 10: Fit the two spindles](images/steps/10-fit-the-two-spindles.jpg)

- The upper one slips over its post and turns freely. If it's tight, rub the post with fine sandpaper.
- The lower one presses onto the motor's flat-sided shaft.

### Step 11: Bolt the film motor on

![Step 11: Bolt the film motor on](images/steps/11-bolt-the-film-motor-on.jpg)

- First wrap its four sides in two bands of polyimide tape, and stick a square on its back. This keeps its metal case from touching the circuit board. Leave its front bare.
- It goes behind the front wall, with its shaft pointing forward and its wires on top.
- Four M2 × 4 mm countersunk screws from the front. Their heads must sit below the surface, or the shutter will catch them.

### Step 12: Test and fit the heat cutout

![Step 12: Test and fit the heat cutout](images/steps/12-test-and-fit-the-heat-cutout.jpg)

- This small switch should cut the film motor's power at about 60 °C. No fuse would stop that motor from overheating, so never leave it out or bridge it.
- Test it first. With the meter across its two wires, it should beep. Warm it with a hair dryer until the beep stops. Let it cool until it beeps again.
- Its case must not beep to either wire. If it does, sleeve it in heat-shrink.
- Stick a strip of black felt, 15 × 7 mm, on one flat side, starting at the end without wires.
- Slide it into the pocket under the motor, felt side down and wires to the back, until the felt is past the low lip. Tug it: it should stay, and lie flat on the motor.

### Step 13: Solder the circuit board

![Step 13: Solder the circuit board](images/steps/13-solder-the-circuit-board.jpg)

- Lay the modules out as shown, on the side away from the camera. From the front: the DRV8833, the two converters, the TMC2209 on its pins, then the RP2040, with its USB socket at the back edge.
- All but the TMC2209 lie flat, since the film motor sits close to them.
- Solder two short 22 AWG wires to the unshrouded half of the polarized plug. Plus goes to the 5 V converter's VIN only. Minus goes to both converters' GND. Leave the 24 V converter's VIN free: it gets its power through the heat cutout, later on.
- Look for bridges with the magnifier.

### Step 14: Mount the circuit board

![Step 14: Mount the circuit board](images/steps/14-mount-the-circuit-board.jpg)

- Check that the tape covers the motor's metal wherever the board comes near it.
- Lay it against its four posts with its front end behind the film motor, then slide it forward past the motor.
- Four M2 × 5 mm screws through its corner holes. If the holes don't meet the posts, drill new ones.

### Step 15: Fit the finder tube

![Step 15: Fit the finder tube](images/steps/15-fit-the-finder-tube.jpg)

- Hold the relay lens by its edge and drop it into the tube's nose. Fix it with two tiny dots of glue at the rim.
- Push the nose through the front wall, and fix it from the front with two M3 × 6 mm screws.

## Part 3: Build the movement

Shutter, claw and bearings: the parts that move the film one frame at a time.

### Step 16: Press the tooth and bearing in

![Step 16: Press the tooth and bearing in](images/steps/16-press-the-tooth-and-bearing-in.jpg)

- Tap the 1 mm pin into the claw's tip until it stands 2.4 mm out of the back.
- Press the bearing in from the front, against its lip.

### Step 17: Press in the shutter's bearings

![Step 17: Press in the shutter's bearings](images/steps/17-press-in-the-shutters-bearings.jpg)

- One in the housing, one in the back of the front plate. Push on the outer ring only.

### Step 18: Glue in the shutter sensor

![Step 18: Glue in the shutter sensor](images/steps/18-glue-in-the-shutter-sensor.jpg)

- Solder three wires to it first. With its marked face toward you and its legs down: red to the left leg, black to the middle one, yellow to the right one. Check with the meter that no two of them touch.
- Set it in its small slot, marked face toward the shutter and just below the surface.

### Step 19: Fit the shutter and its shaft

![Step 19: Fit the shutter and its shaft](images/steps/19-fit-the-shutter-and-its-shaft.jpg)

- Slide the shutter onto the steel pin, with the pin's end level with the shutter's tail. Lock it with an M3 grub screw.
- Push the pin through the bearing. Lay 0.4 mm of card between disc and housing.
- Push the first pulley on from the front, up to the bearing, and lock its grub screw. Pull the card out. It must spin freely without rubbing.

### Step 20: Slide the claw onto the crank

![Step 20: Slide the claw onto the crank](images/steps/20-slide-the-claw-onto-the-crank.jpg)

- Push the bearing on until it meets the shoulder. Ease the crank pin with fine sandpaper if it's tight.
- Turn the claw so that it points up.

## Part 4: Optics and film light

Work clean, and touch glass only by its edges.

### Step 21: Fill the optics block

![Step 21: Fill the optics block](images/steps/21-fill-the-optics-block.jpg)

- Wear gloves, and touch only edges.
- Cube first: look into its front face. You should see along the channel, toward the mirror. If you see the other way, turn it over.
- Then the screen, frosted side toward the cube. Then the mirror, coated side toward the screen.
- A tiny dot of epoxy at an edge holds each one.
- Frosted sheet this thin is hard to find. To make the screen, rub one side of 1 mm clear acrylic in small circles on wet 600 grit paper until it is evenly dull, then rinse it and cut it to size.

### Step 22: Screw in the optics block

![Step 22: Screw in the optics block](images/steps/22-screw-in-the-optics-block.jpg)

- Two M3 × 6 mm screws. Blow out any dust first.

### Step 23: Build the film light's LED panel

![Step 23: Build the film light's LED panel](images/steps/23-build-the-film-lights-led-panel.jpg)

- Cut the LED strip at its marks into two 40 mm pieces and one 30 mm piece.
- Stick them on the white panel between the fine lines, all the same way round: every plus on top. The short one goes at the top.
- On the side with the round notch, join the three pluses to each other with bits of thin wire, then the three minuses. Keep the joints flat.
- Solder a red 26 AWG wire to a plus, and a black one to a minus, each 25 cm long. Check with a meter that plus and minus don't touch.

### Step 24: Fit the light to the hub

![Step 24: Fit the light to the hub](images/steps/24-fit-the-light-to-the-hub.jpg)

- First cut the thread: turn a steel M3 screw 3 mm into the hole in the lens's thick block, from behind, and take it out. Don't go deeper, or it comes out in front.
- Lead both wires from the front into the tunnel beside the hub's opening. They come out of the housing's flat back.
- Drop the panel into the lens, with the wires in the notch, and hold both against the hub. The white nylon screw goes in from behind. Turn it just snug.
- The tunnel keeps clear of the dark room behind the lens, so no light from the hub should reach the film.

## Part 5: Join the front

The housing, belt and front plate go on, and you check the dark side for light leaks while you can still reach everything.

### Step 25: Lower the housing onto the body

![Step 25: Lower the housing onto the body](images/steps/25-lower-the-housing-onto-the-body.jpg)

- Lay the film body on its back.
- Feed the light's two wires through the small hole at the top of the front wall.
- Tape the sensor's three wires into a point, and feed them through the hole beside the finder tube. They come out of the bent hood on the other side.
- As the housing comes down, pull both sets through, so no wire gets pinched.
- Keep the claw pointing up the camera, and guide its tip into the gate's groove. The motor's shaft comes through its own hole. It should drop the last bit with no force.
- Look in through the door: the tooth sits in its slot.

### Step 26: Seal the sensor's wires

![Step 26: Seal the sensor's wires](images/steps/26-seal-the-sensors-wires.jpg)

- Wrap a strip of black felt, 5 mm wide, once round the three wires, and push it into the mouth of the bent hood. Fix it with a drop of epoxy.
- This matters. The electronics side is never quite dark, and only this wall keeps its light off the film.

### Step 27: Fit the belt

![Step 27: Fit the belt](images/steps/27-fit-the-belt.jpg)

- Loop the belt round both pulleys, then slide the second pulley onto the motor's shaft with the belt on it, hub first.
- The hub goes down into the motor's hole. Turn its grub screw to face up the camera, over the shaft's flat, and lock it with a long 1.5 mm key laid in the groove.
- The belt should be snug, not tight. Turn it by hand: one turn of the motor is one turn of the shutter.

### Step 28: Clamp the front together

![Step 28: Clamp the front together](images/steps/28-clamp-the-front-together.jpg)

- Glue the jet intake round the lens opening, red side down.
- Front plate on, with the steel pin in its bearing. Then four M3 × 16 mm screws, a little at a time, corner to corner.
- Turn the motor slowly as you go. Stop if it binds.

### Step 29: Shine a flashlight at the wall

![Step 29: Shine a flashlight at the wall](images/steps/29-shine-a-torch-at-the-wall.jpg)

- Do this now, while you can still reach everything. Put black tape over the open end of the finder tube.
- In a dark room, hold a bright flashlight close to the electronics side, and move it slowly over every screw, hole and edge.
- Look into the film chamber from the door side, and in through the lens opening with the shutter turned open.
- Wherever it glows, add black paint, felt or tape on the electronics side, and look again. Then peel the tape off the tube.

## Part 6: Wire it

No battery anywhere near the camera for this whole part. Have the [wiring diagrams](wiring.md) open beside you.

### Step 30: Put felt round the eyepiece's hole

![Step 30: Put felt round the eyepiece's hole](images/steps/30-put-felt-round-the-eyepieces-hole.jpg)

- Cut a strip of black felt 4 mm wide and about 87 mm long.
- From inside the cover, stick it in the groove inside the round sleeve. Its ends must meet with no gap. If they do gap, cut a new strip rather than patch it.
- This ring rubs on the eyepiece all the way round, so daylight can't creep in beside it.

### Step 31: Fit the dial, two buttons and switch

![Step 31: Fit the dial, two buttons and switch](images/steps/31-fit-the-dial-two-buttons-and-switch.jpg)

- Snap off the potentiometer's small side tab. It goes in from inside, and its nut from outside.
- Turn its shaft to the click in the middle. Push on the dial with its mark at 24, and lock it with a grub screw.
- Check both buttons with the meter. The red one, for film, connects only while you hold it. The white one, for the light, stays on after one press and goes off at the next.
- Solder two wires to each, cover every leg with heat-shrink, and leave off any nut. Glue the red one into its hole under the eyepiece, and the white one into the pod near the front.
- Push the power switch in from outside, with its I up, until it snaps. If it's loose, add a dab of glue.

### Step 32: Put the fuse on the battery wire

![Step 32: Put the fuse on the battery wire](images/steps/32-put-the-fuse-on-the-battery-wire.jpg)

- Work with no battery. Pull a cable tie snug round both wires, right below the post, so they can't slip back up.
- Check with the meter: the red wire goes to the contact marked +, and the black one to the contact marked −. If not, go by the marks and not by the colors.
- Nothing protects the plus wire until it reaches the fuse, so keep it short. Cut it 2 cm below the post, and cut the fuse holder's front lead to 1 cm. Slide heat-shrink on, solder them, and cover all of it, from the post to the holder.
- Put in the 1.25 A slow-blow fuse, and push the holder into its clip under the roof.

### Step 33: Wire the battery side

![Step 33: Wire the battery side](images/steps/33-wire-the-battery-side.jpg)

- Still no battery. Use the thicker 22 AWG wire, and leave enough slack to lay the cover beside the camera.
- Positive: from the fuse to the power switch, then to the shrouded half of the polarized plug.
- Negative: from the mount's black wire straight to that same half.
- Cover the switch's legs and every joint with heat-shrink.
- Check with a meter that plus meets plus. Neither converter forgives a swap. Leave the plug apart for now.
- Nothing else may join the battery wires ahead of the switch.

See the [power wiring diagram](wiring.md#power).

### Step 34: Wire up the circuit board

![Step 34: Wire up the circuit board](images/steps/34-wire-up-the-circuit-board.jpg)

- On the board: 24 V to the film motor driver (TMC2209), with the 100 µF capacitor across it, right way round. Join all grounds.
- Heat cutout: one wire to the plug's plus, the other to the 24 V converter's VIN. Either way round will do. Nothing else may feed that VIN.
- 5 V to the RP2040's 5V pin through the diode, with its stripe toward the RP2040.
- 5 V to the take-up driver (DRV8833) through the 0.1 A resettable fuse. Take it from the converter's side of the diode.
- The RP2040's 3.3 V pin feeds the TMC2209's VIO. Solder one 10 kΩ resistor between VIO and EN: it keeps the film motor off unless the program turns it on.
- Film motor to the TMC2209: black and green are one coil, red and blue the other. Its MS1, MS2 and PDN pins go to ground.
- RP2040 to the TMC2209: GP2 to STEP, GP3 to DIR, GP4 to EN.
- Take-up motor: one wire to the DRV8833's AOUT1, the other to ground. Leave AOUT2 empty. GP6 goes to AIN1, and GP7 to AIN2.
- The other two 10 kΩ resistors: one from AOUT1 to GP27, and one from GP27 to ground. They let the program read how fast the lower spool turns.
- If the DRV8833 board isn't Pololu's, its pins may be marked IN1, IN2 and OUT1. Join its sleep pin (SLP, STBY or EEP) to 3.3 V.
- Shutter sensor: red to the RP2040's 5V pin, black to ground, yellow to GP8.
- Dial: the potentiometer's two outer pins to 3.3 V and ground, the middle one to GP26.
- Red record button: between GP9 and ground.

See the [signal wiring diagram](wiring.md#signals).

### Step 35: Wire the film light

![Step 35: Wire the film light](images/steps/35-wire-the-film-light.jpg)

- Still no battery, so you can solder all of this before anything has power.
- Red: from the power switch's outgoing leg to one pin of the light's button, and from its other pin to the converter's VIN. Either pin will do. That way the fuse and the power switch cut the light off too.
- Black: from the board's ground to the converter's GND.
- Solder the 0.2 A resettable fuse to the converter's VOUT. The converter can't protect itself if the light's wires ever touch, and this fuse should.
- Then the light's red wire goes to that small fuse, and its black one to GND. Slide heat-shrink over it all, and over the button's legs.
- Never join the light to the board's 24 V.

## Part 7: First power, program and bench tests

Do these in order. Each one protects the next.

### Step 36: Check for short circuits first

![Step 36: Check for short circuits first](images/steps/36-check-for-short-circuits-first.jpg)

- No battery, and the polarized plug still apart. Set the meter to beep.
- Touch the mount's + and − contacts. There must be no beep with the power switch at O, and none with it at I and the light's button in.
- Now the board's half of the plug: no steady beep from plus to minus. A short blip is only the capacitor.
- Switch at I: the mount's + contact should beep to the plus of the shrouded half, and its − contact to the minus.
- Slide a battery on, and measure volts at the shrouded half: about 7 to 8.4 V, with plus where the board has plus. Switch off, and take the battery off.
- Join the plug. With the switch at I and the light's button in, there must still be no steady beep at the mount's contacts.
- If any check fails, find out why before you go on.

### Step 37: Check that the motor lets go

![Step 37: Check that the motor lets go](images/steps/37-check-that-the-motor-lets-go.jpg)

- This is the first time that the board gets power. Do it before you load any program.
- Switch at O and the light's button out. Slide a battery on, and switch on.
- Measure on the board: about 24 V, 5 V, and 4.6 to 4.8 V at the RP2040's 5V pin. If any is wrong, or anything gets warm or smells, switch off.
- Turn the belt by hand: it must move freely. If the motor holds, switch off at once and check the 10 kΩ resistor.
- Switch off, and take the battery off. Do that before every repair with the soldering iron from now on.

### Step 38: Set the film motor's current

![Step 38: Set the film motor's current](images/steps/38-set-the-film-motors-current.jpg)

- Do this before you load any program. Many of these drivers come set to about 0.9 A, more than four times what this motor can take, and it would get very hot.
- Find the two sense resistors on the driver. If they're marked R110, the setting is 0.28 V. For R100 it's 0.26 V, and for R150 it's 0.37 V.
- Battery on, and switch on. Set the meter to DC volts, with its black probe on the board's ground and its red one on the driver's small round screw.
- Turn that screw a hair at a time until the meter shows the setting. That gives 0.2 A. Use a plastic screwdriver if you can, and don't let the probe slip.
- Never unplug the motor while the power is on.
- Switch off, and take the battery off.

### Step 39: Load the motor program

![Step 39: Load the motor program](images/steps/39-load-the-motor-program.jpg)

- The program is the file regular-8-camera.uf2. It is in this repository's [`firmware`](../firmware) folder.
- Take the camera's battery off. Never have the USB cable and the battery on together. The diode is only meant as a backstop.
- Hold BOOT on the RP2040 while you plug it into a computer with the USB-C cable.
- Drag the file onto the drive called RPI-RP2. The drive vanishes when it's done.
- Unplug the cable.

### Step 40: Test it on the bench first

![Step 40: Test it on the bench first](images/steps/40-test-it-on-the-bench-first.jpg)

- No USB cable now, and no film in. Keep your fingers off the belt and the claw.
- Battery on. Hold the red button while you switch on, then let go. That starts bench mode, the only time that the RP2040's own light works.
- Turn the dial. The light blinks blue once for 18, twice for 24 and three times for 30. If 18 and 30 are the wrong way round, take the battery off and swap the dial's two outer wires.
- Turn the belt by hand. The light should go white each time the magnet passes the sensor.
- Set the dial to 18, and hold the red button. The first press turns everything slowly, once in two seconds. Look in through the door opening:
- The tooth shows in the slot of the pressure pad. It must come out near the top, move down, and pull back in. If it goes the other way, take the battery off, and swap the film motor's red and blue wires.
- The lower spindle must turn clockwise, seen from the door's side. If it doesn't, take the battery off, and swap the take-up motor's two wires.
- Keep holding until the light stops flickering, about 4 seconds. That measures the take-up motor, and the camera won't film until it has worked once.

### Step 41: Run all three speeds

![Step 41: Run all three speeds](images/steps/41-run-all-three-speeds.jpg)

- Still no film. Switch off, then on again without holding the button. The light stays dark from now on, since it could fog film.
- Set the dial to 18, and hold the red button for a minute. Let go, switch off, and touch the film motor. Warm is fine. If it's too hot to hold a finger on, stop, and set its current again. Do the same at 24 and at 30.
- A second after each stop the motor should let go, so that you can turn the belt by hand.
- Then test a jam. Run it at 24, and hold the lower spindle still with your fingers. Both motors should stop in about a second, and stay off while you hold the button. If they don't, switch off, and find out why before you load any film.
- If it ever stops by itself, try again in bench mode. One white blink means that the shutter stalled, or its sensor isn't working. Two mean that the take-up stalled, or its speed wire to GP27 is loose. After three stops like that in a row, it stays off until you switch the power off and on.
- Switch off, and take the battery off.

### Step 42: Try the film light

![Step 42: Try the film light](images/steps/42-try-the-film-light.jpg)

- Battery on. Point the light at a wall, and don't stare into it.
- Switch on the power, then press the light's button once. It should stay in, and the light should come on. A second press turns it off.
- It should have about 12 V after its small fuse, and 0 V when it's off.
- If a piece of strip stays dark, switch off, take the battery off, and look for a bad joint or a swapped wire.
- The hub's whole round front should glow, and the streaks a little brighter.
- Leave it on for 10 minutes. The hub should get warm, not hot. If it's too hot to keep a finger on, switch off, and check that the strip takes no more than 7.5 W a meter.
- The slits in the streaks let the heat out. Never cover them.

## Part 8: Close it up

Cover, eyepiece, latch, felt, battery and lens.

### Step 43: Close the electronics cover

![Step 43: Close the electronics cover](images/steps/43-close-the-electronics-cover.jpg)

- Switch off and take the battery off.
- Check that the polarized plug is joined, and that the heat cutout still lies flat on the motor.
- Stick the light's converter to the side of the fuse holder with foam tape.
- Tuck the wires clear of the belt and the finder tube.
- Hold the cover 2 mm low and slide it straight on, with its top edge under the battery deck. Then push it up: its long lip hooks in behind the ridge under the deck.
- Two M3 × 6 mm countersunk screws from below hold it there. To take it off again, undo them and let it drop 2 mm first.

### Step 44: Fit the eyepiece

![Step 44: Fit the eyepiece](images/steps/44-fit-the-eyepiece.jpg)

- Drop the lens in from behind. Both its sides are alike. Push the soft eyecup in to hold it.
- Turn the eyepiece gently as you push it in through the felt ring and onto the finder tube. The felt should drag a little on its neck all the way round.
- Slide it in or out until the grain of the frosted screen looks sharp to you. The felt stays on its neck the whole way.

### Step 45: Fit the latch in the film door

![Step 45: Fit the latch in the film door](images/steps/45-fit-the-latch-in-the-film-door.jpg)

- Slip the hook into the slot in the door's front edge, square hole outward, until its springy finger sits in the round end.
- Push the key in from outside, pointing at SHUT, so its square end enters the hook. One M3 × 16 mm countersunk screw holds them. Stop when it's snug.
- Turn the key to OPEN and back. It should click at both ends.

### Step 46: Lay felt in the door's groove

![Step 46: Lay felt in the door's groove](images/steps/46-lay-felt-in-the-doors-groove.jpg)

- Cut the felt into strips 4 mm wide, about 36 cm in all.
- Start at the bottom of the front edge. Go up the front, fold the strip over the corner, along the top, round the back, and along the bottom to where you began. Ease it round the curves, and don't stretch it.
- Where two ends meet, cut them square and butt them tight, with no gap. The two front corners matter most.
- Run a fingernail along it. It should stand out of the groove by about the thickness of a fingernail, the same all round.
- Then stick a small ring of felt on the upper spool guide. It adds a little drag, so the film stays tight.

### Step 47: Slide on the battery and lens

![Step 47: Slide on the battery and lens](images/steps/47-slide-on-the-battery-and-lens.jpg)

- The battery slides on from the back until it clicks. To take it off, press the tab marked RELEASE.
- The mount has no charger or lights of its own, so charge the battery in an ordinary NP-F charger.
- Turn the lens in by hand until its shoulder just meets the front plate. Never force it: the thread is plastic.

## Part 9: Focus, film and first roll

Set the focus, practice with scrap film, hang the door, and shoot.

### Step 48: Check focus at infinity

![Step 48: Check focus at infinity](images/steps/48-check-focus-at-infinity.jpg)

- Take the pad bridge off, and stick frosted tape across the gate, frosted side to the lens.
- Park the shutter open. Point the camera at something far away, but never at or near the sun: it can injure your eye through the lens, finder or magnifier. Look at the tape with the mirror and magnifier.
- The mount is a touch short on purpose, so every lens can reach infinity.
- If the lens is sharp there but its scale reads nearer, lay thin rings under its shoulder until the two agree. Ordinary copy paper is about 0.1 mm thick.

### Step 49: Match the finder to the film

![Step 49: Match the finder to the film](images/steps/49-match-the-finder-to-the-film.jpg)

- With the lens sharp on the tape, look through the eyepiece. The picture there should be sharp too, upright, and show the same edges.
- If it's soft, take the front plate off and slip a strip of thin tape behind one side of the frosted screen, then the other, until both agree.
- Peel off the tape and screw the pad bridge back on.

### Step 50: Practice loading the film

![Step 50: Practice loading the film](images/steps/50-practice-loading-the-film.jpg)

- Switch off and take the battery off first, so the claw can't move near your fingers.
- Practice in daylight with a scrap roll, while the door is still off. Put the full spool on the upper spindle and the empty one on the lower.
- Run the film over the upper roller and under the lower one, as drawn on the door. Pull the pad's tab back, slide the film in sideways against its edge guide, and let go.
- The tooth must sit in a hole. Tuck the end into the empty spool, and turn it twice.
- Now set the dial to 24. Battery on, and keep your fingers clear. Start bench mode: hold the red button while you switch on, then let go.
- Never do that with film in and the dial at 18. The first press would then measure the take-up motor against the film, and save a wrong figure.
- Hold the red button until the whole roll has gone through. It should wind evenly onto the lower spool, with no loose loops. If it bunches up or its holes tear, let go at once.
- Turn the dial while it runs to change how hard the lower spool pulls. Toward 18 is gentler, and toward 30 is harder. Letting go saves it.
- Switch off, and take the battery off.

### Step 51: Hang the film door

![Step 51: Hang the film door](images/steps/51-hang-the-film-door.jpg)

- Turn the key to OPEN. Set the door's knuckle between the two on the body.
- The M3 × 40 mm screw goes up from below. It turns freely until the highest knuckle, where it cuts its own thread. Stop when its head just touches, so the door still swings.
- Shut the door, and turn the key to SHUT until it clicks. The felt should give a little as it shuts. If the hook binds, file its slopes a little.
- Close the door on a strip of paper, and pull it out. It should drag at every place round the edge.
- In a dark room, put a small bright flashlight in the film chamber and lock the door. Look all round the door and the lens. Then shine it in round the eyepiece and the battery mount, and look into the chamber with the door open. Paint or felt any spot that glows.

### Step 52: Load, lock and shoot

![Step 52: Load, lock and shoot](images/steps/52-load-lock-and-shoot.jpg)

- In dim light, with the power off and the battery off, turn the key to OPEN and swing the door back. Load the film as you practiced.
- Shut the door, and turn the key to SHUT until it clicks. Tug the door before you go into the light.
- A side lasts about 1 min 50 s at 18 fps, 1 min 25 s at 24, and 1 min 5 s at 30.
- Keep your eye on the eyecup while you film. When it isn't there, as on a tripod, push the black cap over it, since light that comes in through the eyepiece can fog the film. Never aim at or near the sun: it can injure your eye through the finder, and burn the inside. Cap the lens when you aren't filming.
- Switch on. Hold the red button to film, and let go to stop. The speed takes about 0.7 seconds to build up, and as long to fall, and those frames come out brighter. So press about a second early, and let go a second late.
- The dial counts when you press. Turning it during a shot does nothing.
- It doesn't notice the end of the film, so keep count of your time.
- If the film stops by itself, something may have jammed, or the motor may have got too hot and its heat cutout has switched it off. The program is meant to keep it stopped until you let go and press again. Even so, switch off, and give it half an hour to cool.
- Switch off when you're done. Take the battery off when you put the camera away.
- Then swap the spools over, in dim light, and shoot the other side.

### Step 53: Use the film light

![Step 53: Use the film light](images/steps/53-use-the-film-light.jpg)

- Press the white button once for light, and again to turn it off. If you leave it in, the light comes on with the power switch.
- It's a soft light for close-ups, not for a whole room.
- With the lens at f/1.4 and 24 fps, it should be enough at about 20 cm with ISO 100 film, 25 cm with ISO 200, and 40 cm with ISO 500. These are estimates, so go by a light meter.
- Never shine it into eyes up close.
- Switch it off between shots, to save the battery and keep the hub cool. The power switch turns it off too.

## When something goes wrong

| What happens | Look at |
|---|---|
| Nothing at all when you press the red button | Bench mode has never measured the take-up motor (step 40), or three faults in a row have locked it: switch the power off and on |
| One white blink in bench mode | The shutter stalled, or its sensor isn't seeing the magnet (steps 1, 18 and 25) |
| Two white blinks in bench mode | The take-up stalled, or its speed wire to GP27 is loose (step 34) |
| It works at 18 fps but stalls at 30 | The shutter rubs, the belt is too tight, or the motor's current is set too low (steps 19, 27 and 38) |
| The film motor stops and starts again only after it cools | The heat cutout opened. Find out why before you film again (steps 12 and 38) |
| The picture jumps up and down | The pressure pad sticks, the tooth is worn or short, or the lower spool pulls too hard (steps 2, 16 and 50) |
| Loose loops of film by the lower spool | It pulls too weakly. Turn the dial toward 30 while a bench mode run is going (step 50) |
| Fogged film | Repeat both flashlight tests (steps 29 and 51), and use the eyepiece cap |
