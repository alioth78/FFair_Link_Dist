# FFair_Link Distribution

This repository contains downloadable FFair_Link release packages only.
The application source code is not included here.

## Latest Version

Current release:

```text
FFair_Link rev 0.71
```

Download:

```text
FFair_Link_v0.71.zip
```

The repository also includes the extracted portable folder:

```text
FFairLink0.71
```

## What FFair_Link Does

FFair_Link connects Arduino/Teensy cockpit hardware with supported flight simulators using configurable profiles and simple serial messages.

Supported simulator backends in rev 0.71:

- Microsoft Flight Simulator through FSUIPC7.
- X-Plane 12 through the local X-Plane Web API v3.

## Installation

1. Download `FFair_Link_v0.71.zip`.
2. Extract the full ZIP contents to a local folder.
3. Keep the folder structure unchanged.
4. Run:

```text
FFair_Link.exe
```

Recommended location example:

```text
C:\FFair_Link\
```

Do not run the application directly from inside the ZIP file.

## Requirements

- Windows 10 or Windows 11 x64.
- No separate .NET installation is required; this release is self-contained.

For Microsoft Flight Simulator:

- FSUIPC7 installed and running.
- `FSUIPC_WAPID.dll` must be next to `FFair_Link.exe` for LVars/WASM support.

For X-Plane:

- X-Plane 12.4.0 or newer.
- X-Plane local Web API available at `localhost:8086`.

## Included Content

The rev 0.71 package includes:

- Portable FFair_Link application folder.
- Required DLL files.
- Example/tutorial profiles organized by simulator:
  - `profiles\msfs`
  - `profiles\xplane`
- Public Arduino/Teensy `.ino` examples.
- PDF documentation and examples.
- User README / setup notes.

The private A2A Piper Comanche 2024 cockpit profile and private Comanche sketches are not included.

## Folder Structure

```text
FFairLink0.71\
  FFair_Link.exe
  profiles\
    msfs\
    xplane\
  inos\
  docs\
```

## Changes in rev 0.71

- Added full FFair_Force configuration from the PC.
- Added real-time parameter editing and hardware testing.
- Added FFair_Force profile storage on the PC and EEPROM slot management.
- Added protected factory reset for individual slots or all profiles.
- Improved FFair_Force setup layout and usability.
- Improved serial device connection and monitoring.
- Includes updated MSFS and X-Plane profiles, examples and PDF manuals.

## Basic Usage

1. Start the simulator.
2. Start FSUIPC7 if using MSFS.
3. Connect your Arduino/Teensy device.
4. Run `FFair_Link.exe`.
5. Select simulator and profile.
6. Connect the simulator backend.
7. Connect or find devices.

## Updating

To update FFair_Link:

1. Back up any custom profiles first.
2. Download the new release ZIP.
3. Extract it to a new folder, or replace the previous portable folder.
4. Copy your custom profiles back if needed.

## License and Use

FFair_Link is proprietary software licensed for personal, non-commercial use only, unless otherwise agreed in writing with the author.

For any commercial use, integration, distribution, resale, paid service, training activity, public installation, or professional use related to FFair_Link, please contact:

```text
ffairsystem@gmail.com
```

Copying, modifying, reverse engineering, decompiling, redistributing, sublicensing, publishing, or reusing any part of the application, source code, object code, architecture, user interface, or documentation is not permitted without prior written authorization.

Third-party components remain subject to their own licenses.

## Contact

```text
ffairsystem@gmail.com
```
