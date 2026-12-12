# Strawberry VU

A retro-inspired stereo analog VU meter for [Strawberry Music Player](https://www.strawberrymusicplayer.org/), written in C++ using Qt 6 and PipeWire.

Strawberry VU is a standalone Linux desktop application that captures Strawberry's live audio stream, measures the signal level of each channel, and displays it using animated analog-style needle meters. Rather than relying on simple graphical interpolation alone, the application simulates the inertia, spring stiffness, and damping of a mechanical meter movement.

The project was developed as a recreational exploration of Qt, digital signal processing, Linux audio, and numerical simulation, with inspiration from vintage hi-fi equipment.

![Strawberry VU desktop application with illuminated stereo analog meters](assets/screenshot.png)

## Features

- Independent left and right channel VU meters drawn using `QPainter`.
- Direct capture of Strawberry's playback stream through PipeWire, without interrupting playback.
- 48 kHz, 32-bit floating-point stereo PCM capture.
- Fixed-duration 50 ms RMS measurement windows.
- RMS-to-dBFS conversion and configurable-in-source VU calibration.
- Piecewise linear interpolation across a −20 to +3 VU display scale.
- Simulated mechanical needle dynamics using a second-order system.
- Event-driven audio capture and rendering through Qt signals, slots, and timers.
- Vintage hi-fi-inspired SVU-01 chassis, brushed-metal styling, and amber meter backlighting.
- Responsive meter rendering that preserves the original proportions when resized.
- PipeWire stream reconnection between tracks.
- Standalone x86-64 AppImage distribution with bundled Qt libraries and an embedded application icon.

## Installation

### AppImage (recommended)

The v1.0.0 release is packaged as an x86-64 Linux AppImage. Qt is bundled, so a separate Qt development environment is not required.

Runtime requirements:

- A compatible x86-64 Linux distribution with PipeWire and WirePlumber.
- Strawberry Music Player using the PipeWire audio server.
- The `pw-record` utility available on the host system.

Once published, download `Strawberry-VU-1.0.0-x86_64.AppImage` from the repository's [Releases](../../releases) page. Make the file executable and launch it:

```bash
chmod +x Strawberry-VU-1.0.0-x86_64.AppImage
./Strawberry-VU-1.0.0-x86_64.AppImage
```

Start playback in Strawberry before launching the application. If `pw-record` is missing, install the PipeWire utilities provided by your distribution (`pipewire-utils` on Fedora).

The AppImage has been tested successfully on the development system. Compatibility with other distributions, especially older glibc versions, is not yet verified.

### Tested environments

The v1.0.0 AppImage has been successfully tested on:

- CachyOS (x86_64)
- Fedora Linux with COSMIC (x86_64)

PipeWire, pw-record, and Strawberry Music Player
are required on the host system.

## Build and run from source

### Requirements

- Linux with PipeWire and WirePlumber
- Strawberry Music Player
- Qt 6 (Widgets)
- CMake and a C++17-compatible compiler
- Ninja (for the build commands below)

On Fedora, install the development dependencies and audio utilities:

```bash
sudo dnf install qt6-qtbase-devel cmake gcc-c++ ninja-build pipewire-utils
```

From the repository root:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

Start playback in Strawberry, then launch the application:

```bash
./build/strawberry-vu
```

Strawberry should have an active playback stream before capture begins. The current implementation targets the PipeWire node named `Strawberry` and does not fall back to another audio source.

## System architecture

```mermaid
flowchart TD
    A[Strawberry Music Player] --> B[PipeWire playback stream]
    B --> C[AudioCapture / QProcess]
    C --> D[PCM decoding and stereo separation]
    D --> E[AudioProcessor: RMS, dBFS, VU]
    E --> F[Left VUMeter]
    E --> G[Right VUMeter]
    F --> H[Mechanical simulation and rendering]
    G --> H
```

The application is divided into four main components:

| Component | Responsibility |
| --- | --- |
| `AudioCapture` | Launches `pw-record`, receives raw PCM data, separates stereo channels, and emits calculated VU levels. |
| `AudioProcessor` | Calculates RMS amplitude, dBFS, and calibrated VU levels. |
| `VUMeter` | Maps VU levels to needle angles, simulates mechanical movement, and renders the meter. |
| `Chassis` | Renders the outer enclosure, branding, and channel labels, and hosts the stereo meter layout. |

Qt's signal/slot mechanism connects the audio capture component to each meter independently. Audio processing and graphical rendering remain separate.

## Audio processing

The incoming stream contains interleaved left and right 32-bit floating-point samples. Each stereo frame occupies eight bytes. Complete frames are decoded, while incomplete frames are retained for the next read.

At 48 kHz, each 50 ms measurement window contains 2,400 samples per channel. RMS amplitude is calculated as:

$$
x_{\mathrm{RMS}} = \sqrt{\frac{1}{N}\sum_{i=0}^{N-1}x_i^2}
$$

The RMS amplitude is converted to decibels relative to a normalized full-scale amplitude of 1:

$$
L_{\mathrm{dBFS}} = 20\log_{10}(x_{\mathrm{RMS}})
$$

A calibration offset translates dBFS into the displayed VU level. The current calibration can be adjusted in `AudioProcessor::calculateVU()` to suit different playback levels. Silence is represented by negative infinity before display clamping.

The VU level is clamped to the meter's −20 to +3 VU scale and mapped to a target angle through piecewise linear interpolation between the printed scale markings.

## Mechanical needle simulation

The needle is modelled as a damped second-order rotational system:

$$
J\ddot{\theta}+b\dot{\theta}+k\theta=k\theta_{\mathrm{target}}
$$

where $J$ is rotational inertia, $b$ is damping, $k$ is spring stiffness, and $\theta$ is the instantaneous needle angle.

Angular acceleration is calculated from the difference between the target and actual needle positions, as well as the current angular velocity. Semi-implicit Euler integration is used to update angular velocity and position at each timer interval.

| Parameter | Current tuning |
| --- | ---: |
| Normalized inertia, $J$ | 1.0 |
| Damping, $b$ | 28.0 |
| Spring stiffness, $k$ | 400.0 |
| Damping ratio, $\zeta$ | 0.7 |
| Simulation time step | 16 ms |
| Nominal animation rate | 62.5 Hz |
| Target angle range | −75° to +75° |

These are normalized simulation parameters, tuned for a responsive analog-style movement rather than measured from a physical instrument.

## Project structure

```text
Strawberry-VU/
├── assets/
│   ├── resources.qrc
│   ├── screenshot.png
│   └── strawberry-vu.png
├── include/
│   ├── audiocapture.h
│   ├── audioprocessor.h
│   ├── chassis.h
│   └── vumeter.h
├── packaging/
│   ├── strawberry-vu.desktop
│   └── strawberry-vu.png
├── src/
│   ├── audiocapture.cpp
│   ├── audioprocessor.cpp
│   ├── chassis.cpp
│   ├── main.cpp
│   └── vumeter.cpp
├── CMakeLists.txt
└── README.md
```

## Building the AppImage

Compile a release build from the repository root:

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release -j$(nproc)
```

Download the x86-64 AppImages for [linuxdeploy](https://github.com/linuxdeploy/linuxdeploy/releases) and the [Qt deployment plugin](https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases) into `packaging/`. The packaging icon must have a supported square resolution (256 × 256 pixels is used here).

From the repository root:

```bash
cd packaging
chmod +x linuxdeploy*.AppImage
export QMAKE=$(command -v qmake6)
export NO_STRIP=1

./linuxdeploy-x86_64.AppImage \
    --appdir AppDir \
    --executable ../build-release/strawberry-vu \
    --desktop-file strawberry-vu.desktop \
    --icon-file strawberry-vu.png \
    --plugin qt \
    --output appimage
```

`NO_STRIP=1` bypasses compatibility issues between linuxdeploy's bundled `strip` utility and newer system libraries. Generated AppImages and the temporary `AppDir/` are build artifacts and should not be committed to the source repository.

## Development roadmap

### v1.0.0 — Initial release

- [x] Custom stereo meter rendering
- [x] Needle animation and decibel-to-angle mapping
- [x] Live Strawberry audio capture
- [x] Stereo PCM decoding and RMS processing
- [x] Mechanical needle simulation
- [x] Fixed-duration RMS measurement windows
- [x] Vintage hi-fi faceplate and backlighting
- [x] Responsive meter scaling
- [x] Automatic stream reconnection between tracks
- [x] Application icon and desktop entry
- [x] Portable AppImage packaging

### Potential future improvements

- [ ] User-adjustable input sensitivity and persistent settings
- [ ] Playback state handling and return to rest when the stream stops
- [ ] Always-on-top and compact window modes
- [ ] Step-response characterization and ballistics tuning
- [ ] Native PipeWire integration (potential future replacement for `pw-record`)

## Current limitations

Strawberry VU currently depends on the external `pw-record` utility and a matching active Strawberry playback node. Stream reconnection between tracks is supported, but handling of stopped or missing playback streams can be improved. Calibration remains adjustable in source rather than through the user interface. The AppImage bundles Qt but relies on the host audio stack and `pw-record`. The meter is an analog-inspired visualization and has not been validated against a formal VU meter standard; it is not intended as a calibrated professional measurement instrument.

---

An independent project inspired by vintage analog audio equipment. Not affiliated with the Strawberry Music Player project.