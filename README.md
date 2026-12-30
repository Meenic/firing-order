# Firing Order

Engines you can drive from your terminal. Every sound is simulated live in C++.

![The dashboard while driving the Grand Prix V10](media/screenshot.png)

**Demo** (starts muted, so turn the sound on):

https://github.com/user-attachments/assets/b5b5ff63-2c3f-48f5-8596-4575a4eb0f26

## Download

Get your system's file from the [latest release](https://github.com/Meenic/firing-order/releases/latest) and unpack it.

### Windows

64-bit Intel or AMD. If Windows says it protected your PC, choose "More info", then "Run anyway".

### macOS

macOS 11 or later, Apple Silicon or Intel. The program isn't signed by Apple, so run this once before you start it:

```shell
xattr -c firing-order
```

### Linux

x86-64, Ubuntu 22.04 or Debian 12 and newer. It needs ALSA (`libasound.so.2`), which most desktops already have.

## Get started

Open a terminal in the program's folder. It must be at least 80 x 24.

```shell
./firing-order
```

In the Windows Command Prompt, run `firing-order`.

Press `G` for the automatic gearbox and hold `W`, or press `A` and let it drive itself.

### Render WAV files

```shell
./firing-order --render 3 v10.wav 30        # 30 seconds of engine 3
./firing-order --render 3 cabin.wav 30 2    # the same from the cabin (0 outside, 1 engine bay)
./firing-order --render grand-prix-v10 pass.wav 30 3  # drive-by from the roadside
./firing-order --render-all sounds 30       # every engine
```

An engine's id works in place of its number, like `--render nissan-350z z.wav 30`. Numbers can change between releases, ids don't. `./firing-order --ids` lists them.

### Test the engines

```shell
./firing-order --test
```

Checks idle speed, peak rpm and loudness for every engine.

## Controls

### Keyboard

|               | Keys                                                                                                                             |
| ------------- | -------------------------------------------------------------------------------------------------------------------------------- |
| **Pedals**    | `W` or `↑` gas, `S` or `↓` brake, `V` clutch, `Space` blips, gas in gear, `0`-`9` hold it at a set position, from closed to full |
| **Gears**     | `X` up, `Z` down, `G` automatic gearbox, `B` launch control                                                                      |
| **Engine**    | `←` `→` change engine, `E` ignition, `K` cold start                                                                              |
| **Sound**     | `C` moves the microphone (outside, engine bay, cabin, drive-by), `+` `-` volume, `R` records to a WAV file                       |
| **Dashboard** | `U` switches between km/h and mph, `Backspace` clears the peaks and times                                                        |
| **Other**     | `A` drives itself, `T` traction control, `L` stalling, `Q` quit                                                                  |

- **Launch control:** stop, then press `B`. It picks first gear and holds the brake and the gas. Press `B` again to let go of the brake: the gas stays full until you press `W`, `S` or `0`-`9`. Hold `S` to call it off. You can also hold both pedals yourself in first gear, then let go of the brake. It works on everything with a gearbox.
- **Stalling** is off by default. Press `L` to turn it on: in a manual gearbox, releasing the clutch at idle with no gas then stalls the engine. Hold the clutch or shift to neutral, and press `E` to restart. Auto-drive and the automatic gearbox keep slipping the clutch so they do not stall.
- **The g-meter** fills to the right when the car speeds up and to the left when it brakes. The two numbers after `peak` show the hardest braking and strongest acceleration in g. They hold until you change engines, press `Backspace` or restart the program.
- **The timers** run by themselves and count simulated time:
  - **0-100 km/h** starts when the car moves off. Slowing down by more than 5 km/h cancels it.
  - **100-0 km/h** starts when you brake down through 100, and also shows the distance. Letting go of the brake cancels it.

  In mph they measure 0-60 and 60-0, with the distance in feet.
- **Recordings** go into the current folder, named after the engine: `Muscle_V8_recording_1.wav`.

On Linux and macOS, use a terminal that reports key releases, such as kitty, Ghostty or foot. WezTerm can too, once you set [`config.enable_kitty_keyboard = true`](https://wezterm.org/config/lua/config/enable_kitty_keyboard.html). Others work, but the pedals are less precise and you can't hold two at once, so use `B` for launch control.

### Controller (Windows)

The gamepad uses XInput. Xbox 360, Xbox One and Xbox Series controllers work directly. DualShock 4 and DualSense controllers work through an XInput wrapper such as DS4Windows or Steam Input.

| Xbox               | DualShock / DualSense | Action                     |
| ------------------ | --------------------- | -------------------------- |
| `RT` / `LT`        | `R2` / `L2`           | Gas / brake (analog)       |
| `RB` / `LB`        | `R1` / `L1`           | Gear up / down             |
| Left stick down    | Left stick down       | Clutch (analog)            |
| `B`                | Circle                | Automatic gearbox          |
| `X`                | Square                | Traction control           |
| `Y`                | Triangle              | Auto-drive                 |
| `Start`            | Options               | Ignition                   |
| `A`                | Cross                 | Cold start                 |
| `Back`             | Share / Create        | Microphone                 |
| D-pad left / right | D-pad left / right    | Change engine              |
| D-pad up / down    | D-pad up / down       | Volume up / down           |
| `L3` / `R3`        | `L3` / `R3`           | Blip the throttle / record |

## Engines

| Type                       | For example                                           |
| -------------------------- | ----------------------------------------------------- |
| **V engines**              | Muscle V8, Exotic V10, Grand Tourer V12               |
| **Sixes, fives and fours** | Turbo Straight-six, Rally Five-cylinder, 1.9 TDI      |
| **Bikes and oddballs**     | Superbike Four, Twin-rotor Rotary, Fart Engine        |
| **Heavy and airborne**     | Semi-truck Diesel, Radial Aircraft, Fighter-plane V12 |

Run `./firing-order --list` to see them all.

### Add your own engine

Copy a file in [`engines/`](engines), change the numbers and build again: firing order, displacement, pipe lengths, redline and so on. The build finds the new file, and loudness sets itself. The file's name is the engine's id. The build and `./firing-order --test` catch common mistakes.

Want it in the project? See [CONTRIBUTING.md](CONTRIBUTING.md).

## How it makes sound

The program simulates each engine 96,000 times a second, and the sound comes out of that:

- Every cylinder has a volume, pressure, temperature and gas mass.
- Valves open by crank angle, and gas flows through them.
- Fuel burns, a little differently each time, and pushes the piston, which turns the crankshaft.
- Pressure waves run through the headers, mufflers and tailpipes and bounce off every joint.
- A clutch, gearbox, tyres and car set the load on the engine.

So the V8 burble comes from its firing order, and the boxer rumble from headers of unequal length. The physics is simplified: it aims for believable sound, not engineering accuracy.

## Building from source

`firing-order.cpp` is the program, and every engine is a file in [`engines/`](engines). CMake puts them together.

### CMake (any system)

```shell
cmake -S . -B build
cmake --build build --config Release
```

The program goes in `build/`, or in `build\Release\` with Visual Studio.

### One file, without CMake

The latest release also has the whole program as one file: [`firing-order.cpp`](https://github.com/Meenic/firing-order/releases/latest/download/firing-order.cpp). Download it and run one command.

Until v1.5.0, `firing-order.cpp` in the repository was that file. Now it needs the engines, so it no longer builds on its own. To make the single file from your own copy, run `cmake -P single-file.cmake`. It goes in `build/`.

#### Linux

```shell
g++ -O2 -std=c++17 firing-order.cpp -o firing-order -pthread -ldl
```

#### macOS

```shell
clang++ -O2 -std=c++17 firing-order.cpp -o firing-order -framework AudioToolbox
```

#### Windows (Visual Studio developer prompt)

```shell
cl /O2 /std:c++17 /EHsc /utf-8 firing-order.cpp
```

These commands put the program in the current folder. Keep optimisation on: an unoptimised build may be too slow for live sound. Run `./firing-order --test` to check every engine on your computer.

## Use as a library

A game can include the simulation and drive an engine with its own car. Nothing here opens a window or a sound device: you ask for samples when you need them. Use the [single file](#one-file-without-cmake).

```cpp
#define FIRING_ORDER_NO_APP
#include "firing-order.cpp"             // in one source file of your program

std::atomic<double> rpm{900}, gas{0};   // your game writes these, from any thread

Engine engine(makeEngines()[0]);        // or your own EngineSpec. Takes a moment, so not on the audio thread
Studio studio;                          // microphone and volume

// Call engine.warmStart() once before the sound starts, then fill stereo 48 kHz buffers on the audio thread.
void audioCallback(float* stereo, int frames) {
    flushDenormals();
    engine.hold(rpm, gas, false, true, 1.0 / 60);   // spark cut, ignition, and seconds to glide to the new speed
    studio.render(engine, stereo, frames);
}
```

- Each engine has an `id` that never changes, such as `muscle-v8`. Its name and place in the list can change, so find it by `id`.
- `hold()` and `render()` use no locks and no memory allocation. Call everything on `Engine` from the audio thread.
- The glide hides the steps between your updates. Set it to the time between two of them, or a bit more.
- `click()` plays a gear going in, and `setFiring()` makes a cylinder misfire.

## How it was made

Claude Opus 5.6 wrote and tested the original code from my prompts and feedback. It can't hear, so it tuned the sound by measuring it: harmonics, idle speed, rev times and noise.

## Prior work

Other projects and writing on engine sound from simulation and physical models:

- [engine-sim](https://github.com/ange-yaghi/engine-sim) by Ange Yaghi - Real-time combustion engine simulator that makes its sound from the simulation
- [enginesound](https://github.com/DasEtwas/enginesound) by DasEtwas - Procedural engine sound generator in Rust, loosely based on the paper below
- S. Baldan, H. Lachambre, S. Delle Monache and P. Boussard, [Physically informed car engine sound synthesis for virtual and augmented environments](https://doi.org/10.1109/SIVE.2015.7361287) - SIVE 2015
- Andy Farnell, _Designing Sound_ - Book on procedural audio, with a car engine model built in Pure Data

## Documentation

- [Contributing](CONTRIBUTING.md)
- [Roadmap](ROADMAP.md)

## Support

This is free and open source and always will be. If you had fun with it and want to help with development costs, you can [sponsor me on GitHub](https://github.com/sponsors/Meenic). Thanks!

## Licence

[MIT](LICENSE)
