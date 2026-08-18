# FFair_Link Distribution

This repository is the official download location for FFair_Link Windows
releases. Application source code is maintained separately in the
[FFairLinkCode repository](https://github.com/alioth78/FFairLinkCode).

## Latest release: v0.8.1 beta

[Download FFairLink-0.8.1-win-x64.zip](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.1/FFairLink-0.8.1-win-x64.zip)

FFair_Link v0.8.1 is a self-contained Windows x64 package. A separate .NET
installation is not required.

SHA-256:

```text
CF811594C36866D5D5E2FD12A6B090656C66780EF39520BFE7C8EB38D08AA385
```

This is a beta release intended for initial user testing. Back up custom
profiles before installing or updating.

## What FFair_Link does

FFair_Link connects Arduino and Teensy cockpit hardware to flight simulators
through configurable device profiles. It supports simulator-to-device outputs,
physical inputs, FFair_IO configuration and FFair_Force configuration.

Supported simulator backends:

- Microsoft Flight Simulator through FSUIPC7.
- X-Plane 12 through the local X-Plane Web API.

Supported device transports:

- Serial/USB.
- Ethernet/UDP, including automatic endpoint discovery.

## Installation

1. Download `FFairLink-0.8.1-win-x64.zip` from the release link above.
2. Extract the complete ZIP to a writable local folder.
3. Keep the folder structure unchanged.
4. Run `FFair_Link.exe`.

Do not run the executable directly from inside the ZIP and do not initially
install the beta under `Program Files`.

Recommended location:

```text
C:\FFair_Link\
```

## Requirements

- Windows 10 or Windows 11 x64.
- No separate .NET runtime installation.

For Microsoft Flight Simulator:

- FSUIPC7 installed and running.
- `FSUIPC_WAPID.dll` must be next to `FFair_Link.exe` for LVars/WASM support.

For X-Plane:

- X-Plane 12 with its local Web API available at `localhost:8086`.

## Clean-start behaviour

On a clean installation, FFair_Link starts with Microsoft Flight Simulator and
the `Tutorial Minimum Cessna 152` profile selected.

- Simulator and device automatic connections are disabled.
- Serial COM ports are intentionally empty.
- UDP devices use automatic discovery where provided.

Select the correct COM port or discover the device before connecting.

## Included profiles

### Microsoft Flight Simulator

- `Tutorial Minimum Cessna 152`: minimum switch and LED Serial example.
- `FFair Force Generic`: generic FFair_Force device and force profile.

### X-Plane

- `Tutorial Minimum Cessna`: minimum Serial example and UDP discovery example.
- `FFair_IO_TEST`: compact FFair_IO profile covering digital, rotary, analog,
  LED, Servo and USB joystick definitions.
- `AFL C172 DIG`: tested Airfoillabs Cessna 172 Digital profile combining
  FFair_IO and FFair_Force.

## Arduino content

The package includes the canonical FFairLink Arduino library:

```text
arduino\FFairLink\
arduino\FFairLink-0.9.0.zip
```

Install the library ZIP in the Arduino IDE using **Sketch > Include Library >
Add .ZIP Library**.

Included minimum sketches:

- `inos\MINIMUM01_C152_v1_0`: Serial example for MSFS and X-Plane.
- `inos\MINIMUM01_C152_v1_0_UDP`: Ethernet/UDP example for X-Plane.

Both examples use Arduino pin 2 with `INPUT_PULLUP`; connect the switch between
pin 2 and GND. The simulator bus state controls `LED_BUILTIN`.

## Changes in v0.8.1

- Added the FFair_IO setup workflow and Servo/PWM compatibility protection.
- Improved rotary encoder handling and device communication reliability.
- Added selected beta profiles for MSFS and X-Plane.
- Added matching minimum Serial and Ethernet/UDP examples.
- Bundled the FFairLink Arduino library and its installable ZIP.
- Removed machine-specific COM assignments from distributed profiles.
- Disabled automatic connections for a predictable first start.
- Improved distribution packaging and validation.

See [CHANGELOG.md](CHANGELOG.md) for the release history.

## Updating

To update FFair_Link:

1. Back up custom profiles and device configuration files.
2. Download and extract the new release to a new folder.
3. Copy back only the custom profiles you need.
4. Select the required simulator, profile and device ports again.

## Reporting beta issues

When reporting a problem, include:

- FFair_Link version.
- Simulator and aircraft.
- Device type and transport (Serial or UDP).
- Profile name.
- Relevant log messages and reproducible steps.

Use the repository's
[Issues section](https://github.com/alioth78/FFair_Link_Dist/issues) for beta
feedback.

## License and use

FFair_Link is proprietary software licensed for personal, non-commercial use
only, unless otherwise agreed in writing with the author.

Commercial use, integration, redistribution, resale, paid services, training
activities, public installations or professional use require prior written
authorization. Third-party components remain subject to their own licenses.

Contact: `ffairsystem@gmail.com`
