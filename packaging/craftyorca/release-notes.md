**Test build.** The profiles slice cleanly, but parallel, mirror and backup modes, mixed nozzle sizes and the new start G-code have not been confirmed on a real printer. Expect rough edges.

CraftyOrca is an unofficial build of OrcaSlicer for Craftbot Flow, Flow XL, Flow IDEX, Flow IDEX XL, Flow Wide XL, Craftbot 3, XL, Plus Pro, Plus and 2.

## Install
Pick the file for your computer below. If yours isn't listed, that build isn't ready yet.

| Computer | File |
|---|---|
| Windows, 64-bit | `CraftyOrca_Windows_Installer_..._x64.exe` |
| Mac with an M-series chip | `CraftyOrca_Mac_..._AppleSilicon.dmg` |
| Intel Mac | `CraftyOrca_Mac_..._Intel.dmg` |
| Linux PC | `CraftyOrca_Linux_..._x86_64.AppImage` |
| Linux on ARM64 | `CraftyOrca_Linux_..._aarch64.AppImage` |

None of these are signed with a paid developer certificate, so your computer may warn you the first time.

- **Windows:** run the installer. If SmartScreen appears, choose **More info**, then **Run anyway**.
- **Mac:** open the .dmg and drag CraftyOrca to Applications. If macOS blocks it, go to **System Settings > Privacy & Security** and choose **Open Anyway**.
- **Linux:** make the AppImage executable (`chmod +x`), then run it. It is built on Ubuntu 24.04, so older distributions may not run it.

Then pick your Craftbot printer in the setup wizard. CraftyOrca installs next to a regular OrcaSlicer and keeps its own settings, so import any presets you want to bring over.

## New in this build
- **CraftyOrca has its own version number**, starting at 1.0.0. The OrcaSlicer version it is based on is shown beside it in the About window. The plus in 2.5.5+ means it has everything in OrcaSlicer 2.5.5 and some newer changes.
- **Modifiers that only change speeds no longer add walls.** Before, a modifier with its own wall speed, gap fill speed or infill / wall overlap got extra walls around it inside the part. Now the walls stay whole and only the part inside the modifier prints at its speed. Modifiers that change how walls are built, such as the number of walls, still get their own.
- Fixed solid infill printed over Arachne walls on some layers, from OrcaSlicer 2.5.5.

### Added in the last test builds
- **Six more printers:** Craftbot 3, XL, Plus Pro, Plus, 2 and Flow Wide XL. None has been tried on a real printer yet.
- On the Craftbot 3, choose the same print mode on the printer's screen as in CraftyOrca. The Craftbot 3, XL, Plus Pro, Plus and 2 print from a USB stick, not over the network.
- **A different nozzle size on each head.** On the IDEX printers, set the **Left** and **Right** nozzle in the Printer panel, for example 0.4 mm on one head and 0.8 mm on the other.
- Use Normal mode for two sizes. Parallel and mirror need the same size on both heads; if the sizes differ, CraftyOrca says so and doesn't slice.
- **Nozzle type** in the same panel sets the nozzle material.

## What's in it
- Craftbot Flow G-code flavor
- Printer, filament and process profiles for 0.25, 0.4, 0.6 and 0.8 mm nozzles
- Parallel, mirror and backup modes on the IDEX printers: pick one from **IDEX mode** in the Printer panel, or use the IDEX icon beside the plate
- The second head preheats before its turn in two-material prints
- Sending prints to the Flow printers over the network

## Before you print
- Check the start G-code against what you use now.
- Make the first parallel, mirror or mixed-nozzle print small, watch the first layer, and stay near the power switch.

Report problems in this repository's Issues, not to the OrcaSlicer project. Include your printer model and the G-code or project file.
