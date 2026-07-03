FFair_Link 0.7
===============

Installation
------------
1. Extract this FFairLink0.7 folder anywhere on your PC.
2. Run FFair_Link.exe from this folder.
3. Keep the included DLL files in the same folder as FFair_Link.exe.

Requirements
------------
- Windows x64.
- Microsoft .NET 8 Desktop Runtime installed.
- For Microsoft Flight Simulator support: FSUIPC7 installed and running.
- For MSFS LVars/WASM support: FSUIPC_WAPID.dll must be present next to FFair_Link.exe. This package includes it when available.
- For X-Plane support: X-Plane 12.4.0 or newer with the local Web API available at localhost:8086.

Folders
-------
- profiles: FFair_Link profiles, organized by simulator:
  - profiles\msfs
  - profiles\xplane
- inos: example Arduino/Teensy sketches.
- docs: PDF manuals and examples.

Included profiles
-----------------
This distribution includes only tutorial/example profiles. Private cockpit profiles are not included.

Notes
-----
Do not move DLL files away from FFair_Link.exe.
Profiles can be copied, edited, cloned, and migrated inside FFair_Link.
If a simulator or device is not connected, FFair_Link will show the corresponding OFF/disconnected state.

Contact
-------
ffairsystem@gmail.com
