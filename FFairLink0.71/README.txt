FFair_Link rev 0.71
===================

Installation
------------
1. Extract the complete FFairLink0.71 folder to any writable location on your PC.
2. Keep all included files and folders together.
3. Run FFair_Link.exe.

FFair_Link rev 0.71 is distributed as a self-contained Windows x64 application.
The .NET Desktop Runtime does not need to be installed separately.

Simulator requirements
----------------------
Microsoft Flight Simulator:
- FSUIPC7 must be installed and running.
- FSUIPC_WAPID.dll must remain next to FFair_Link.exe for LVar support.

X-Plane 12:
- X-Plane 12.4.0 or newer is required.
- FFair_Link connects to the local X-Plane Web API v3.

Folders
-------
profiles\msfs
  Profiles used with Microsoft Flight Simulator.

profiles\xplane
  Profiles used with X-Plane 12.

inos
  Public example Arduino and Teensy sketches.

docs
  User manual and examples in PDF format.

Profile storage
---------------
FFair_Link always uses the profiles folder located beside FFair_Link.exe.
Profiles created or edited by the application are stored inside this folder.

FFair_Force PC profiles are stored inside the corresponding device folder:
profiles\<simulator>\<profile>\devices\force_profiles

Important
---------
- Do not run FFair_Link directly from inside the ZIP file.
- Do not move individual DLL files away from FFair_Link.exe.
- Extract the complete folder before running the application.
- Personal settings and profiles should be backed up before replacing a distribution folder.

Contact
-------
ffairsystem@gmail.com
