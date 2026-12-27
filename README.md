<div align="center">

<img src="resources/images/OrcaSlicer_gradient.svg" alt="CraftyOrca logo: two print heads printing a whale tail" width="180">

# CraftyOrca

**OrcaSlicer for Craftbot Flow printers, with parallel and mirror printing and mixed nozzle sizes built in.**

[Download](https://github.com/Fisheye3D/CraftyOrca/releases) · [Report a problem](https://github.com/Fisheye3D/CraftyOrca/issues) · [What's different](#whats-different-from-orcaslicer)

</div>

> [!WARNING]
> **This is a test build.** The profiles slice cleanly, but the start G-code, the parallel, mirror and backup modes, and mixed nozzle sizes haven't been confirmed on a real printer yet. Check your G-code, start with a small print, and stay near the power switch the first time you use a new mode or two nozzle sizes.

## Supported printers

| Printer | Nozzles (mm) | Print modes |
|---|---|---|
| Craftbot Flow | 0.25, 0.4, 0.6, 0.8 | Normal |
| Craftbot Flow XL | 0.25, 0.4, 0.6, 0.8 | Normal |
| Craftbot Flow IDEX | 0.25, 0.4, 0.6, 0.8 | Normal, parallel, mirror, backup |
| Craftbot Flow IDEX XL | 0.25, 0.4, 0.6, 0.8 | Normal, parallel, mirror, backup |

The Craftbot 3, XL, Plus Pro and Flow Wide XL aren't included. For those, use [Skoma93's OrcaSlicer for Craftbot](https://github.com/Skoma93/OrcaSlicer).

## What's different from OrcaSlicer

**Printing**
- A Craftbot Flow G-code flavor that sends only commands the stock Craftbot firmware lists
- IDEX modes through OrcaSlicer's own IDEX support, set separately for each plate
- In parallel and mirror, each head uses the temperature of its own filament
- In two-material prints, the second head warms up with the bed, waits on standby and heats fully about 45 seconds before its turn
- A 15 mm prime on every head change

**Different nozzle sizes on each head**
- Pick the **Left** and **Right** nozzle right in the Printer panel, such as 0.4 for walls and 0.8 for infill, without opening the printer settings
- Line widths, retraction and layer height limits follow the nozzle on each head
- Set what the nozzles are made of in **Nozzle type**, beside the printer
- Parallel and mirror need the same size on both heads, and CraftyOrca stops you if they differ

**Presets**
- Printer, print and filament presets for every printer above
- 11 more filament presets for the Flow IDEX XL: PLA, PLA Silk, PETG, PETG-CF, ABS, ASA, PA, PA-CF, PC, PVA and TPU
- Dual Material and Soluble Support print presets for the IDEX printers with 0.4 mm nozzles

**Network**
- Send prints straight to the printer. The password is kept in your system's credential store, not in the preset.

**The app**
- Its own name, icon and settings folder, so it installs next to a regular OrcaSlicer
- No automatic updates from OrcaSlicer, which would replace this build. **Check for Updates** opens the releases page here.

Everything else is OrcaSlicer. Its [wiki](https://www.orcaslicer.com/wiki) covers the rest of the program.

## Install

Get the latest build from the [releases page](https://github.com/Fisheye3D/CraftyOrca/releases). Each release lists the files it has and how to open them on your system. The builds aren't signed with a paid developer certificate, so your computer may show a warning the first time.

To bring over your own presets, export them from your other slicer and import them here.

## Using two nozzle sizes

<img src="docs/images/nozzle-sizes.png" alt="The Printer panel in Normal mode, with a 0.4 nozzle on the left head and a 0.6 on the right" width="383">

*A 0.4 nozzle on the left head and a 0.6 on the right, in Normal mode.*

On a Craftbot Flow IDEX or IDEX XL:

1. In **Prepare**, set **IDEX mode** to **Normal**, the mode that prints with two sizes. Then set **Left** and **Right** in the Printer panel to the nozzles on your printer.
2. Load a filament for each head: filament 1 prints with the left head and filament 2 with the right.
3. Choose what each head prints. Give a whole part to a filament, or use the filament settings under **Multimaterial > Filament for Features** in the print settings, such as filament 2 for sparse infill.
4. Pick a layer height both nozzles can print. With 0.4 and 0.8, that is 0.16 to 0.30 mm.

To keep the combination, save it as your own printer preset. If you use your own print presets, enter their line widths in percent, not mm, so they fit both nozzles.

## Printing in parallel or mirror mode

1. Choose a Craftbot Flow IDEX or IDEX XL printer.
2. In **Prepare**, pick a mode from **IDEX mode** in the Printer panel. It applies to the selected plate.
3. Or use the IDEX icon at the bottom of the column beside the plate: right-click for the list, left-click to step through it. Both change the same setting.
4. Set **Left** and **Right** to the same nozzle size. CraftyOrca won't slice the plate if they differ.
5. Put your part on the left half. A ghost shows where the second head prints its copy.

![Mirror mode picked in the Printer panel, with the plate split into a zone for each head](docs/images/mirror-mode.png)

*The plate in Mirror mode. The left side is for your part, the gold side is where the right head prints the copy, and parts must stay out of the red strip so the heads don't collide. The two nozzle sizes still differ here, so **set them to the same size before you slice**.*

| Mode | What it does | G-code |
|---|---|---|
| Normal | Prints with one or two materials | `M9006 S0` |
| Mirror | The right head prints a mirrored copy | `M9006 S1` |
| Parallel | The right head prints an identical copy | `M9006 S2` |
| Backup | Selects the firmware's backup mode | `M9006 S5` |

## Build it yourself

| System | Command |
|---|---|
| Windows | `build_win.bat -d`, then `build_win.bat -s` |
| macOS | `./build_release_macos.sh` |
| Linux | `./build_linux.sh -u`, then `./build_linux.sh -dsi` |

You need the same tools as for OrcaSlicer; its [build guide](https://www.orcaslicer.com/wiki/how_to_build) lists them. The `craftyorca` branch holds this build, and `main` follows the official OrcaSlicer.

## Reporting a problem

Open an [issue here](https://github.com/Fisheye3D/CraftyOrca/issues), not with the OrcaSlicer project. Include your printer model, the CraftyOrca version, and the project file or G-code.

## Credits and license

- [OrcaSlicer](https://github.com/OrcaSlicer/OrcaSlicer), which this is built on, and the projects behind it: Bambu Studio, PrusaSlicer, SuperSlicer and Slic3r. Its [original README](https://github.com/OrcaSlicer/OrcaSlicer#readme) has the full history and credits.
- [Skoma93](https://github.com/Skoma93/OrcaSlicer), whose Craftbot fork the printer profiles, G-code flavor and network printing grew from

CraftyOrca is licensed under the [GNU Affero General Public License, version 3](LICENSE.txt), like OrcaSlicer. It's an unofficial community project and isn't affiliated with or endorsed by Craftbot or OrcaSlicer.

Notices carried over from OrcaSlicer:
- The pressure advance pattern test is adapted from Andrew Ellis' generator, itself adapted from Sineos' generator for Marlin. Both are licensed under GPL version 3.
- The optional Bambu networking plugin is based on non-free libraries from Bambu Lab.
