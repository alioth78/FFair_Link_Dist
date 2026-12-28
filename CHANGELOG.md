# FFair_Link release notes

## 0.9.0-beta · Windows x64

[Windows x64 installer](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.9.0-beta/FFair_Link_Setup_0.9.0-beta.exe) · [AI device kit](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.9.0-beta/FFairLink_AI_Kit.zip)

- **Preview** reads the connected simulator and shows the calculated value without sending it to the device.
- **Test** uses a value you enter for the selected mapping. Test an output without the simulator, or an input without the physical device.
- **Send** now transmits manual messages. Separate messages with a semicolon, for example `VOLTS=1;ALPHA=0.15;IAS=65`.
- Import checks simulator compatibility, including legacy device JSON and nested rules. The compact item editor gives expressions more room.

No firmware update is required. Back up your profiles, close device editors and use **About > Check for updates**.

## 0.8.9-beta · Windows x64

[Windows x64 installer](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.9-beta/FFair_Link_Setup_0.8.9-beta.exe) · [AI device kit](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.9-beta/FFairLink_AI_Kit.zip)

- **Create device with AI** saves an offline kit with the Arduino library, instructions, four sketches and seven device mappings for MSFS and X-Plane 12. Bring your own assistant. No user profiles are included.
- Export selected devices or a complete profile, including optional FFair_IO and FFair_Force setups. Import by double-click or drag and drop. Review before confirming.
- Choose separate application and profile locations during installation.
- Save the full activity log as text or clear it from the right-click menu.

No device firmware update is required. From 0.8.8-beta, close editors and use **About > Check for updates**. Back up profiles before upgrading.

## 0.8.8-beta · Windows x64

[Download the installer](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.8-beta/FFair_Link_Setup_0.8.8-beta.exe) · [Installation and profile migration](README.md)

This beta tests the in-app update from 0.8.7-beta. It requires no firmware changes and adds no simulator or device features over that build.

### Installation and updates

- Install FFair_Link per user with the .NET runtime included, a Start menu entry and an optional desktop shortcut.
- Use **About > Check for updates** to check GitHub for a compatible version. After confirmation, FFair_Link checks the installer size and SHA-256, runs setup and reopens.
- If an update is interrupted, run the installer again. User profiles and preferences are stored separately from the application.

### Changes for users moving from the portable releases

- Manage aircraft profiles in a shared Documents library. Import existing aircraft folders or restore individual factory templates.
- View live connection metrics and grouped device controls. Open the FSUIPC offsets PDF from **Browse Offsets**.
- Restrict serial discovery to selected ports. **Find** remembers exclusions and offers an optional DTR retry. Manual and automatic connections use assigned ports.
- Use MSFS HVars and write indexed X-Plane datarefs.
- Configure FFair_IO per device, add joystick types directly and set up local PWM control. Lighting PWM is available on P129–P160 with compatible firmware. Local PWM requires IOCFG 6 or later.
