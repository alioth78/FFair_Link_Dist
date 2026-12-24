# FFair_Link for Windows

**[Download FFair_Link 0.8.9-beta for Windows x64](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.9-beta/FFair_Link_Setup_0.8.9-beta.exe)** · 60.3 MB · .NET included

[Release notes](https://github.com/alioth78/FFair_Link_Dist/releases/tag/v0.8.9-beta) · [What's new](CHANGELOG.md) · [Report an issue](https://github.com/alioth78/FFair_Link_Dist/issues)

FFair_Link connects cockpit hardware to Microsoft Flight Simulator and X-Plane 12. Use aircraft profiles to map switches and encoders to simulator commands, drive indicators and instruments from simulator data, and configure FFair_IO and FFair_Force devices. Arduino and Teensy projects can communicate over USB serial or Ethernet/UDP using the included FFairLink library.

## Install

1. Download **FFair_Link_Setup_0.8.9-beta.exe**. The two **Source code** archives on GitHub contain distribution documentation. Use the EXE to install the application.
2. Run the installer on Windows 10 or 11 x64 with your regular user account. You can add a desktop shortcut during setup.
3. Launch **FFair_Link** from the Start menu.

The default installation folder is `%LocalAppData%\Programs\FFair_Link`. If you already use FFair_Link, back up your profiles before upgrading.

## Connect your first device

| Simulator | Connection | Included tutorial |
| --- | --- | --- |
| Microsoft Flight Simulator | Start FSUIPC7 with the simulator | Tutorial Cessna 152 |
| X-Plane 12 | Enable access to the local X-Plane Web API | Tutorial Cessna 172 |

A clean installation starts with the MSFS tutorial selected. Automatic connections are off and COM assignments are blank.

1. Select the simulator and matching aircraft profile.
2. Select **MINIMUM01** for USB serial or **MINIMUM01_UDP** for Ethernet. Load the matching sketch below if you are building the tutorial hardware.
3. For serial devices, assign the COM port or use **Find**. Exclude ports used by other applications. An optional DTR retry can reset boards on the selected ports.
4. Connect the simulator and device. The tutorial switch controls the parking brake. The built-in LED follows the simulated electrical bus.

**Connect** and **Connect devices** use the assigned COM ports. Run **Find** again if a device changes ports.

## Arduino and Teensy

In the Arduino IDE, choose **Sketch > Include Library > Add .ZIP Library** and select `arduino\FFairLink-0.9.0.zip` from the installation folder. The library has its own version number.

| Connection | Sketch folder under `inos` |
| --- | --- |
| USB serial | `MINIMUM01_C152_v1_0` |
| Ethernet/UDP | `MINIMUM01_C152_v1_0_UDP` |

Both sketches work with either tutorial. Connect a switch between digital pin 2 and GND. The sketch uses the internal pull-up and `LED_BUILTIN`. For UDP, check the MAC address and fallback network settings before uploading.

## Create device with AI

Use **Create device with AI** above the device table or [download the kit](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.9-beta/FFairLink_AI_Kit.zip). Attach it to your assistant and ask it to read `START_HERE.md`. Describe your board, controls, simulator and aircraft. Check the wiring and mappings before uploading a sketch. Drop the resulting device JSON onto **Devices** in the matching simulator profile.

## Profiles and updates

Share a profile via **Export profile...** or right-click a device to export just that device. Double-click a `.ffairprofile` or `.ffairdevice` file or drop it on **Devices** to preview the import.

Setup lets you choose a separate profile library. The default profile folder is `Documents\FFairSystem\FFair_Link\profiles`. Back up the entire folder to include device settings and hardware configurations.

- **Moving from a portable installation** — Select the simulator, choose **Import from folder...** and select the aircraft folder containing `profile.json`. Keep the old folder until you have checked your settings.
- **Restoring an example** — Use **Import factory profile**. Both simulators include generic FFair_IO and FFair_Force profiles. Check the pin assignments against your hardware before writing a configuration to a board.
- **Updating** — Save your changes and close device editors. Choose **About > Check for updates**, then **Download and install**. FFair_Link verifies the download and reopens after installation. Beta users can receive beta and stable releases.
- **Uninstalling** — Remove FFair_Link from Windows Settings > Apps. Profiles and preferences are retained.

## Verify the installer

Compare the SHA-256 shown by PowerShell with the value below.

```powershell
Get-FileHash .\FFair_Link_Setup_0.8.9-beta.exe -Algorithm SHA256
```

```text
b6f847a11cf78b705c66e4850483d52e036e06aec70ce9408dbd8148a3f6a205
```

## Feedback and licensing

When [reporting a beta issue](https://github.com/alioth78/FFair_Link_Dist/issues), include the application version, simulator, aircraft, profile, device, connection type, steps to reproduce and relevant log messages.

FFair_Link is proprietary software licensed for personal, non-commercial use only, unless otherwise agreed in writing with the author.

Commercial use, integration, redistribution, resale, paid services, training activities, public installations or professional use require prior written authorization. Third-party components remain subject to their own licenses.

Contact [ffairsystem@gmail.com](mailto:ffairsystem@gmail.com).
