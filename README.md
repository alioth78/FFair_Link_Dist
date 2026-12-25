# FFair_Link

Connect Arduino, Teensy, FFair_IO and FFair_Force to **Microsoft Flight Simulator** or **X-Plane 12** over USB serial or Ethernet/UDP.

**[Download for Windows x64](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.9-beta/FFair_Link_Setup_0.8.9-beta.exe)** · 0.8.9-beta · 60.3 MB · Free for personal, non-commercial use

> [!NOTE]
> **Windows installation notice**
>
> FFair_Link is not digitally signed yet, so Windows SmartScreen may show a warning. Select **More info → Run anyway** only if you trust the source and downloaded the installer from the official FFairSystem website or GitHub repository.

[AI device kit](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.9-beta/FFairLink_AI_Kit.zip) · [What's new](CHANGELOG.md) · [FFairSystem](https://www.ffairsystem.com/link)

<p align="center">
  <img src="images/ffair-link-0.8.8-beta-main-hd.png" width="720" alt="FFair_Link with the Cessna 152 profile, USB and UDP devices, and activity log">
</p>

## Connect your first device

Run the installer on Windows 10 or 11 x64, then select your simulator and aircraft profile.

| Simulator | Connection | Included tutorial |
| --- | --- | --- |
| MSFS | Start FSUIPC7 with the simulator | Cessna 152 |
| X-Plane 12 | Enable the local Web API | Cessna 172 |

For USB, use **Find** or select the COM port. Connect the simulator, then switch on your device in the list.

<details>
<summary>Try the Arduino tutorial: one switch and one LED</summary>

1. In Arduino IDE, choose **Sketch > Include Library > Add .ZIP Library**. Select `arduino\FFairLink-0.9.0.zip` from the installation folder.
2. Connect a switch between D2 and GND. Upload the matching sketch from `inos`:

| Connection | Device | Sketch |
| --- | --- | --- |
| USB serial | MINIMUM01 | `MINIMUM01_C152_v1_0` |
| Ethernet/UDP | MINIMUM01_UDP | `MINIMUM01_C152_v1_0_UDP` |

For UDP, check the MAC address and fallback network settings before uploading. Both sketches work with either tutorial.

</details>

## Map controls and instruments

Double-click a device to edit both directions and check live traffic. In the tutorial, **Device → Sim** sets the parking brake from a switch. **Sim → Device** lights the onboard LED when the aircraft has electrical power.

![Device editor showing the electrical bus output, parking brake input and live traffic](images/ffair-link-0.8.8-beta-device-hd.png)

## Build a device with AI

Choose **Create device with AI** or [download the kit](https://github.com/alioth78/FFair_Link_Dist/releases/download/v0.8.9-beta/FFairLink_AI_Kit.zip). Attach the ZIP to your assistant and try this prompt:

> Read START_HERE.md. I have an Arduino Uno and a rotary encoder on pins 2 and 3. I want to adjust the altimeter in the X-Plane 12 Cessna 172. Give me the sketch, device JSON and wiring diagram.

Check the wiring and mappings, upload the sketch, then drop the JSON onto **Devices** in the matching profile.

## Share and update

- **Share:** Choose **Export profile** or right-click a device to export it separately. Drop a `.ffairprofile` or `.ffairdevice` file onto **Devices** to preview it.
- **Update:** Back up your profiles, close device editors and select **About > Check for updates**.

<details>
<summary>Profile location and migration</summary>

The default folder is `Documents\FFairSystem\FFair_Link\profiles`. Back up the entire folder, including device setups. Uninstalling the app keeps your profiles.

From a portable installation, select the simulator and choose **Import from folder**. Select the aircraft folder containing `profile.json`. Keep the original until you verify the import.

Use **Import factory profile** to restore tutorials or generic FFair_IO and FFair_Force profiles.

</details>

<details>
<summary>Verify the 0.8.9-beta installer (SHA-256)</summary>

Compare the SHA-256 shown by PowerShell with the value below.

```powershell
Get-FileHash .\FFair_Link_Setup_0.8.9-beta.exe -Algorithm SHA256
```

```text
b6f847a11cf78b705c66e4850483d52e036e06aec70ce9408dbd8148a3f6a205
```

</details>

---

[Report an issue](https://github.com/alioth78/FFair_Link_Dist/issues) · [Contact FFairSystem](mailto:ffairsystem@gmail.com)

FFair_Link is proprietary software licensed for personal, non-commercial use only, unless otherwise agreed in writing with the author.

Commercial use, integration, redistribution, resale, paid services, training activities, public installations or professional use require prior written authorization. Third-party components remain subject to their own licenses.
