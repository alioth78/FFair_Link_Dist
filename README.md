# FFair_Link

FFair_Link is a portable Windows application for connecting Arduino/Teensy sketches with Microsoft Flight Simulator through FSUIPC.

This repository contains release packages only. The application source code is not included here.

## Download

Go to the **Releases** section and download the latest `.zip` package:

```text
FFair_Link_vX.X.zip
```

Each release package includes:

- Portable FFair_Link application folder.
- User README / setup notes.
- Included Arduino/Teensy `.ino` examples.
- Included sample profiles.

## Installation

1. Download the latest release `.zip`.
2. Extract the complete ZIP contents to a local folder.
3. Keep the folder structure unchanged.
4. Run the FFair_Link executable from the extracted portable folder.

Recommended location example:

```text
C:\FFair_Link\
```

Avoid running the application directly from inside the ZIP file.

## Documentation

The extracted package includes a `Docs` folder with the program user manuals and usage examples.

## Requirements

- Windows 10 or Windows 11.
- Microsoft Flight Simulator.
- FSUIPC installed and configured.
- Supported Arduino/Teensy device firmware, where applicable.

## Included Profiles

The distribution may include sample profiles such as:

- Tutorial Minimum Cessna 152
- Tutorial Asobo Cessna 152
- Tutorial A2A Piper Comanche

Profiles are provided as examples and can be adapted to your own hardware setup.

## Included INO Examples

The distribution may include Arduino/Teensy sketches such as:

- `MINIMUM01_C152_v1_0`
- `TUTORIAL01_v1_1`

Upload the appropriate sketch to your device using the corresponding Arduino/Teensy development tools.

## Basic Usage

1. Start Microsoft Flight Simulator.
2. Ensure FSUIPC is running.
3. Connect the supported hardware device.
4. Start FFair_Link.
5. Load or select the desired profile.
6. Verify that the device is detected and communicating.

## Updating

To update FFair_Link:

1. Download the new release ZIP.
2. Extract it to a new folder or replace the previous portable folder.
3. If you have custom profiles, back them up before replacing files.
4. Start the new version and verify your configuration.

## License and Use

FFair_Link may be used freely for personal and non-commercial use.

For professional, commercial, training, integration, redistribution, or organizational use, please contact the author before use.

The application source code is not distributed with this release. Modification, reverse engineering, redistribution of modified versions, or removal of author notices is not permitted without written authorization.

All rights reserved except for the permissions explicitly granted above.

## Important Notes

- Do not delete or rename files inside the portable folder unless instructed.
- Back up custom profiles before updating.
- Example profiles and sketches may require adaptation for your specific hardware.
- This repository is for downloadable releases only.

## Support

For issues, suggestions, or release notes, use the information provided with each release package.
