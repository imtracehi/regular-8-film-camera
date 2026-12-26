# Tests

These run the real compiled program on a simulated RP2040 ([rp2040js](https://github.com/wokwi/rp2040js)), with a simple physical model around it: a shutter with its magnet, a take-up motor with friction and inertia, and a roll of film that grows.

They can't show whether real motors, real friction and real film behave the same way.

```sh
npm install
./get-bootrom.sh      # fetches the RP2040's boot ROM, which isn't kept here
node run.mjs speeds   # one test
node run.mjs all      # all of them, which takes a while
```

They read `../regular-8-camera.uf2`, and an `.elf` file with the program's symbols from `../build`, so build the program first. Set `FIRMWARE_DIR` and `NM` if yours are elsewhere.

| Test | What it checks |
|---|---|
| `speeds` | Exact film speed, start and stop times, and that it parks with the shutter closed |
| `side` | A whole side of film at each speed, with an even pull |
| `jam` | The film motor jams or loses power: it stops, stays stopped, and locks after three faults |
| `takeup` | The lower spool jams, or its speed wire comes loose |
| `sensor` | The shutter sensor is unplugged or stuck, or the motor loses steps |
| `button` | Bouncing contacts, quick taps, and the button held while the power comes on |
| `bench` | Bench mode: the slow first press, the measurement, and the pull setting |
| `hang` | The watchdog resets a hung program |
