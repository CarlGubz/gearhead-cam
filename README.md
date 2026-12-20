# Gearhead CAM

<p align="center">
  <img src="app/branding/png/mitcad-128.png" width="96" alt="The Gearhead CAM icon: a teal gear on a graphite tile with a G cut into its hub as a toolpath">
</p>

**Gearhead CAM** is an open-source, parametric desktop CAD/CAM application
for Windows, Linux and macOS (Apple Silicon, macOS 14.4 or newer). You
model parts and assemblies with sketches, constraints and a feature
history, then take them straight to manufacturing: CNC milling and
turning with toolpath simulation and post-processors, laser and sheet
cutting, and 3D printing through your slicer.

Gearhead CAM is a derivative of [MitCad](https://github.com/mitcad/Mitcad)
(MIT license). It keeps **every feature** of MitCad and changes three
things: the **name**, the **colors of the interface** (and the icon), and
the **design file extension**, which is now **`.ghcam`**, fully compatible
with MitCad's `.mitcad` files.

---

## Contents

- [What is new in Gearhead CAM](#what-is-new-in-gearhead-cam)
- [Features](#features)
- [The .ghcam file format](#the-ghcam-file-format)
- [The Gearhead CAM color palette](#the-gearhead-cam-color-palette)
- [Installing and running](#installing-and-running)
- [Building from source](#building-from-source)
- [Command line, scripting and AI assistants](#command-line-scripting-and-ai-assistants)
- [Settings, data folders and environment variables](#settings-data-folders-and-environment-variables)
- [Automatic updates](#automatic-updates)
- [Online services](#online-services)
- [What was renamed and what was kept](#what-was-renamed-and-what-was-kept)
- [Tests](#tests)
- [Repository layout](#repository-layout)
- [Status and known gaps](#status-and-known-gaps)
- [FAQ](#faq)
- [License and credits](#license-and-credits)

---

## What is new in Gearhead CAM

| Area | MitCad | Gearhead CAM |
|---|---|---|
| Name in the window, menus, dialogs, messages, installers, docs and all 30 translation languages | MitCad | **Gearhead CAM** |
| Interface accent (selection, focus ring, chosen tab, primary buttons, toolbar icons) | Blue `#1a6ee0` / `#5aa2ff` | **Machined teal `#00737d` / `#3fc1cc`** |
| Dark theme chrome | Blue-grey `#141518` / `#1f2024` | **Teal-tinted graphite `#101415` / `#1a2123`** |
| Light theme chrome | Blue-grey `#e4e7ec` / `#f8f9fb` | **Neutral steel `#e4e8e8` / `#f8fafa`** |
| Application icon | Hexagonal "C" | **Teal gear with a "G" toolpath** |
| Design file extension | `.mitcad` | **`.ghcam`** (new designs); `.mitcad` still opens, saves, links and versions |
| Settings and data folders | `Mitcad/Mitcad` | **`GearheadCAM/GearheadCAM`**, so both programs can be installed side by side |
| macOS bundle identifier | `fi.nocodo.mitcad` | **`dev.gearhead.gearheadcam`** (a CMake cache variable) |
| Automatic updates | MitCad's signed releases | **Off until you add your own release key** (so a Gearhead CAM build never installs MitCad over itself) |

Nothing was removed: every command, workspace, importer, exporter, post
processor, analysis, test and translation of MitCad is still here.

---

## Features

### Parametric modeling with a history

- **Sketches** with geometric constraints, driving and driven dimensions,
  snaps and auto constraints, projections, construction geometry, text,
  fonts and QR codes, sketch blocks and patterns.
- **A feature timeline**: roll back, edit, reorder, suppress and group
  features; parameters hold expressions with units; changing a dimension
  rebuilds the model.
- **Solid features**: Extrude, Thin Extrude, Revolve, Sweep, Loft, Rib,
  Web, Hole (with clearance, counterbore, countersink and heat-set insert
  presets), Thread (modeled and cosmetic), Shell, Fillet, Chamfer, Draft,
  Knurl, Emboss and Wrap Onto, Flex, Cell Grid, patterns, Press Pull,
  Move Face, Delete Face, Fill Cavity, Panelize, Dogbone, Kerf Cuts and
  more.
- **Curves and surfaces**: helix, 3D equation, isoparametric, blend,
  composite, offset, projected and intersection curves; the Surface tab.
- **Sheet metal**: flanges, bends, flat patterns, Convert to Sheet Metal.
- **Assemblies**: components, joints that move them, motion, explode
  views, interference and minimum distance checks, a bill of materials.
- **Configurations**, rule blocks and table-driven parameters.
- **Drawings**: sheets with views, sections, dimensions and annotations,
  exported as PDF, SVG, DXF and DWG.

### Analysis and inspection

Measure, section analysis, physical properties and center of mass, draft,
accessibility, curvature, zebra, isocurve, continuity, thickness, symmetry,
print analysis (overhangs, thin walls, narrow gaps), point cloud deviation.

### Manufacturing (the "CAM" in Gearhead CAM)

- **CNC milling**: 2.5D and 3-axis operations, adaptive clearing, rest
  clean-up, drilling cycles, Make Hole Operations, entries, leads and
  tabs, router bits and Router Edge milling.
- **Turning**: lathe operations with live tools on the C axis, Y axis,
  B head and sub-spindle support, manual G-code.
- **Tools and machines**: tool libraries and tool cribs, a holder library,
  a speeds and feeds calculator, machine models with tables, fixtures and
  tool changers, setup sheets.
- **Simulation**: a simulation timeline and player with stock simulation,
  stock-to-part comparison (left stock, over-cut, gouges), lit tool,
  holder and spindle solids.
- **Post-processors**: Haas, LinuxCNC, Mach, GRBL, MASSO, Carvera, Estlcam,
  RepRapFirmware and Millennium OS, plus posts of your own.
- **Laser and sheet cutting**, sheet parts grouped by material and
  process, cut sheets.
- **3D printing**: send bodies directly to Bambu Studio, OrcaSlicer, QIDI
  Studio, PrusaSlicer or UltiMaker Cura; print profiles, plates and
  split-for-bed.

> CAM output is experimental, as it was in MitCad: check every program in
> simulation and on the machine with care before you cut.

### Many file formats

FreeCAD, `.f3d`/`.f3z`, SolidCraft and `.ipt`/`.iam` files open with their
history. IFC and `.rvt`/`.rfa` building models open with their storeys and
elements. DWG drawings open with their 3D solids and blocks, `.3dm` models
with their polysurfaces, meshes and blocks; `.sldprt`/`.sldasm`, glTF and
KiCad boards are read too. Gearhead CAM imports and exports STEP, IGES,
BRep, STL, OBJ, DXF and 3MF, imports SVG, and exports USDZ, glTF, web pages
and drawings. The full table: [docs/user-guide.md](docs/user-guide.md#file-formats).

### Everything else from MitCad

A path-traced **rendered view** (Cycles on the CPU, CUDA on NVIDIA, Metal on
macOS) with Render Image; **version history** of projects in git;
**libraries** of parts, fasteners, profiles and materials; **tutorials**;
an **AI chat** and the **Model Context Protocol** server; a **command
line** (`mitcad-cli`); docked and floating layouts, workspaces, command
search, shortcuts, light and dark themes; 30 interface languages.

---

## The .ghcam file format

`.ghcam` is Gearhead CAM's design file: one design (or assembly) in a
single UTF-8 JSON text file, with its sketches, features, parameters,
components, appearances, drawings and CAM setups.

### Compatibility with .mitcad

A `.ghcam` file holds **exactly the same format** as a MitCad `.mitcad`
file. The JSON inside still starts with `"format": "mitcad"` and carries the
same `version`, so:

- Gearhead CAM **opens, saves, links, inserts, versions and lists** both
  `.ghcam` and `.mitcad` designs. Existing projects keep working unchanged,
  including assemblies that link `.mitcad` components.
- **New designs are saved as `.ghcam`**: File › Save As, new designs in the
  Projects panel and the project picker, Save Component, Save Single Body,
  Save Version As, designs made by AI agents (`DesignN.ghcam`) and chat
  copies (`<name> with conversation.ghcam`).
- Saving an existing `.mitcad` file keeps its name and extension; nothing
  is renamed behind your back.
- **To convert**, use File › Save As and keep the suggested `.ghcam`
  extension, or simply rename the file: the contents need no change. Links
  from assemblies point at file names, so rename linked components through
  the Projects panel (which updates references) rather than in a file
  manager.
- MitCad can open a `.ghcam` file if you rename it to `.mitcad`.

### Where the extension is handled

| Layer | What it does with `.ghcam` |
|---|---|
| `app/framework/DesignSuffix.hpp` | One place for the rule in the Qt application: `designSuffix()`, `isDesignSuffix()`, `hasDesignSuffix()`, `withoutDesignSuffix()`, `designNameFilters()`, `designFilterPatterns()` |
| `app/files/FileFormats.cpp` | `.ghcam` is `FileKind::Design`; Open and Import filters list `*.ghcam *.GHCAM *.mitcad *.MITCAD` |
| Projects panel, project picker, Start page, recent files, locks, cloud and community views, publication, agent folders | Detect, list, strip and add the design extension through the helpers above |
| Rust core (`core/vcs`, `core/cloud`, `core/model`, `core/ffi`) | Version history, cloud working copies, links, community parts, CAM machine tables and the MCP server accept both extensions |
| `mitcad-cli` | `diff`, `mesh-compare` and every command that takes a design path accept `.ghcam` |
| Windows installer (`packaging/windows/filetype.nsh`) | Registers `.ghcam` and `.mitcad` to the design ProgID and the Explorer thumbnail handler |
| Linux (`packaging/linux/mitcad-mime.xml`) | `*.ghcam` and `*.mitcad` are globs of the `application/x-mitcad` MIME type (desktop entry, thumbnailer) |
| macOS (`app/packaging/macos/Info.plist.in`) | The design document type and its exported UTI list both extensions (Finder, Quick Look thumbnails) |

Autosave snapshots, the project folder `.mitcad/`, design packages and the
bundled tutorial and fixture files keep their internal names; they are
not files you open by hand.

---

## The Gearhead CAM color palette

All colors live in one table, `app/framework/Theme.cpp` (`ColorRole`),
documented in [docs/ui-conventions.md](docs/ui-conventions.md#4-colors).
Gearhead CAM changed the chrome's roles; the status colors (red error,
yellow warning, green success), the 3D view's selection blue and magenta
hover, the axes and the analysis palettes keep their meaning.

![An illustration of the Gearhead CAM chrome palette on the light and dark themes (a mock-up of the colors, not a screenshot)](docs/images/gearhead-cam-palette.png)

| Role | Light | Dark | Used for |
|---|---|---|---|
| `Action` (accent) | `#00737d` | `#3fc1cc` | chosen tab, primary button, focus ring, selected rows, toolbar icons |
| `AccentText` | `#ffffff` | `#061416` | text on the accent |
| `Window` | `#e4e8e8` | `#101415` | behind the panels, menu bar, Windows 11 title bar |
| `Surface` | `#f8fafa` | `#1a2123` | panels, toolbar, dialogs |
| `Raised` | `#e9eded` | `#252e31` | buttons, hovered controls, tooltips |
| `HoverFill` | `#dcefef` | `#28393b` | a hovered row or cell |
| `BoundText` on `BoundFill` | `#00535b` on `#d2edef` | `#c6f1f4` on `#15464d` | values bound to formulas (fx) |
| `TimelineMarker` | `#22373c` | `#c2d4d7` | the timeline's marker |
| `SearchMatch` | `#8a3ab0` | `#d29bff` | search matches (violet, so they never read as the accent) |

Every value meets the project's contrast rules (text at least 4.5:1 and
indicators at least 3:1 on every surface, WCAG 2.2 AA), which the unit
test `app.unit` › `color_roles` checks. To make your own theme, change the
rows of `ColorRole` in `Theme.cpp`, keep `docs/ui-conventions.md` in step,
and run that test. On macOS the chrome's selection follows the system
accent color, as before.

---

## Installing and running

Gearhead CAM is distributed as source. Build it as described below; the
packaging targets produce:

- **Windows**: an NSIS installer and a ZIP (`cmake --build --preset dev
  --target package`), installed per user to
  `%LOCALAPPDATA%\Programs\GearheadCAM` or for all users to
  `Program Files\GearheadCAM`.
- **Linux**: an AppImage `GearheadCAM-<version>-x86_64.AppImage`
  ([docs/development.md](docs/development.md#linux-appimage)), plus
  `.deb`/`.rpm` packages ([docs/linux-packages.md](docs/linux-packages.md)).
- **macOS**: `Gearhead CAM.app` in `GearheadCAM-<version>-macos-arm64.dmg`
  (`tools/package-macos.sh`).

Start the program and open a design with File › Open, or from the
command line:

```bash
mitcad --open path/to/bracket.ghcam   # the executable keeps its internal name
```

Quick start, the window, every command and shortcut:
[the user guide](docs/user-guide.md).

---

## Building from source

Gearhead CAM is C++17 (Qt 6 Widgets, Open CASCADE Technology) and Rust (the
model, the solver and the file import), built with CMake and Ninja;
Corrosion builds the Rust crates and CXX bridges the two languages.
Versions used in development: Qt 6.12 LTS, OCCT 8.0.1 (built by vcpkg with
the patches in [third_party/vcpkg-ports](third_party/vcpkg-ports/README.md)),
and the Rust toolchain pinned in [rust-toolchain.toml](rust-toolchain.toml).

The configure presets in [CMakePresets.json](CMakePresets.json)
(`linux-debug`, `linux-release`, `macos-debug`, `macos-release`,
`windows-release`) take vcpkg and Qt from the environment variables
`VCPKG_ROOT` and `QT_ROOT_DIR`. The setup scripts write a local
`CMakeUserPresets.json` with a `dev` preset that sets them. Build and test
in an isolated environment (dependency build scripts run third-party
code): [docs/development.md](docs/development.md).

### Linux

Requirements: GCC 13+ or Clang, CMake 3.25+, Ninja, Rust, vcpkg and Qt
6.8+. On Ubuntu 24.04:

```bash
sudo tools/dev-env/install-packages.sh
tools/dev-env/setup-user.sh
cmake --preset dev && cmake --build --preset dev && ctest --preset dev
```

The first configure builds OCCT and the renderer's libraries with vcpkg
(about 30 minutes). The application is `build/dev/app/mitcad`; use
`linux-release` for performance measurements.

The rendered view needs the renderer's libraries: the setup scripts run
`tools/dev-env/build-cycles.sh --cuda` (`build-cycles.ps1 -Cuda` on
Windows, `build-cycles-macos.sh` on macOS) once
([docs/rendering.md](docs/rendering.md#building)); `MITCAD_RENDER_CUDA=0`
leaves out the CUDA kernels on a development machine.

### Windows

Requirements: Visual Studio 2022 or newer with the C++ desktop tools.

```bat
powershell -ExecutionPolicy Bypass -File tools\dev-env\setup-windows.ps1 -Repo <checkout>
tools\dev-env\msvc.cmd cmake --preset dev
tools\dev-env\msvc.cmd cmake --build --preset dev
tools\dev-env\msvc.cmd ctest --preset dev
```

The application is `build\dev\mitcad.exe` (with Qt's `bin` on `PATH`) and
needs OpenGL 2.1+. Without a GPU, build Mesa's llvmpipe with
`tools/dev-env/setup-mesa-windows.ps1` and configure with
`-DMITCAD_MESA_DIR=<dir>/bin`.

### macOS

Requirements: Apple Silicon, macOS 14.4 or newer, the Xcode Command Line
Tools.

```bash
tools/dev-env/setup-macos.sh
cmake --preset dev && cmake --build --preset dev && ctest --preset dev
```

The application is `build/dev/app/mitcad.app`; `tools/package-macos.sh`
renames it `Gearhead CAM.app` in the disk image. Before a public release,
set your own bundle identifier: `-DMITCAD_BUNDLE_ID=com.example.gearheadcam`
(it is fixed forever after the first release: Keychain items and the
settings file depend on it).

### Regenerating the icon

The icon's sources are `app/branding/mitcad.svg` (64 px and up) and
`app/branding/mitcad-small.svg` (below 64 px). After changing them run
`tools/make-icons.sh` (needs `rsvg-convert` and ImageMagick), which writes
`app/branding/png/*.png` and `app/branding/mitcad.ico`; the macOS `.icns`
is made at build time.

---

## Command line, scripting and AI assistants

`mitcad-cli` (installed next to the application; in the AppImage
`GearheadCAM.AppImage cli <arguments>`) drives designs without the window:

```bash
mitcad-cli info bracket.ghcam --json
mitcad-cli run make-bracket.json --save bracket.ghcam
mitcad-cli export bracket.ghcam bracket.step
mitcad-cli export-drawing bracket.ghcam bracket.pdf
mitcad-cli diff bracket.ghcam old/bracket.mitcad --geometry
mitcad-cli render bracket.ghcam -o bracket.png --size 1600x1200
mitcad-cli convert old.mitcad new.ghcam
```

`mitcad-cli --help` lists every command (imports of each format, exports,
version history, libraries, rendering).

**Model Context Protocol**: `mitcad-cli mcp --workspace /absolute/path`
starts a headless MCP server over stdio for a local AI client; it makes and
opens documents, runs modeling commands and queries, saves editable `.ghcam`
(or `.mitcad`) files and exports geometry inside the workspace. Add
`--read-only` to only inspect. `mitcad-cli mcp --connect` connects an agent
to the running desktop application. Details: [docs/mcp.md](docs/mcp.md).
The model API reference: [core/model-api/src/reference](core/model-api/src/reference/README.md).

---

## Settings, data folders and environment variables

Gearhead CAM keeps its settings and data under its own name, apart from an
installed MitCad:

| Platform | Settings | Data (libraries, autosave, logs) |
|---|---|---|
| Linux | `~/.config/GearheadCAM/GearheadCAM.conf` | `~/.local/share/GearheadCAM/GearheadCAM/` |
| Windows | `HKCU\Software\GearheadCAM\GearheadCAM` | `%APPDATA%` / `%LOCALAPPDATA%\GearheadCAM\GearheadCAM\` |
| macOS | `~/Library/Preferences/dev.gearhead.GearheadCAM.plist` | `~/Library/Application Support/GearheadCAM/GearheadCAM/` |

New projects go to `Documents/GearheadCAM` by default. To carry your MitCad
settings over, use Preferences › Export Settings in MitCad and Import
Settings in Gearhead CAM.

Administrators can switch update checks off with the policy
`HKLM\SOFTWARE\Policies\GearheadCAM\GearheadCAM\DisableUpdateCheck = 1`
(Windows) or the environment variable `MITCAD_NO_UPDATE_CHECK=1`.

Environment variables and CMake options keep their `MITCAD_` prefix (for
example `MITCAD_SETTINGS_DIR`, `MITCAD_AUTOSAVE_DIR`, `MITCAD_HEIF`,
`MITCAD_RENDER_CUDA`), so existing scripts and CI setups work unchanged;
see [What was renamed and what was kept](#what-was-renamed-and-what-was-kept).

---

## Automatic updates

The update machinery (signed manifests, per-user and all-users installs,
the updater) is all still there, but MitCad's public release key was
removed from [packaging/update-key.txt](packaging/update-key.txt). Without
a key a build makes no update checks, and it can never verify, and so
never install, a MitCad release over Gearhead CAM.

To ship your own signed updates:

1. Make a key pair with `mitcad-release` and put the public key (64 hex
   digits) on its own line in `packaging/update-key.txt`. Keep the private
   key out of the repository ([docs/updates.md](docs/updates.md)).
2. Point `kStableManifest` and `kReleases` in
   `app/update/UpdateSettings.cpp`, `kAllReleasesUrl` in
   `app/update/ReleaseNotesWindow.hpp` and the CMake cache variable
   `MITCAD_RELEASE_URL` at your repository's releases.
3. Build the release, then `cmake --build --preset dev --target
   update-manifest` and publish the installer, the AppImage, the disk image
   and `update-manifest.json` as release assets.

---

## Online services

Some features talk to online services that MitCad runs and that still
point at MitCad's servers in this source: **Gearhead CAM Cloud** (projects,
sharing, community, feedback; `https://cloud.mitcad.org`), the texture and
library downloads, the tutorial catalog, the issue form
(`MITCAD_ISSUE_URL`) and the user guide link (`MITCAD_GUIDE_URL`). They
keep working as they did, and they are features, so they were not
removed. If you distribute Gearhead CAM, point them at services of your
own (`app/cloud/CloudService.cpp`, the CMake cache variables
`MITCAD_ISSUE_URL` and `MITCAD_GUIDE_URL`) or make clear to your users that
these are MitCad's services. Local modeling, CAM, rendering, the CLI and
the MCP server need no account.

---

## What was renamed and what was kept

**Renamed** (everything a user reads):

- The program's name in all UI text, messages, model error messages,
  tooltips, the About box, window titles, `--version`, the desktop entry,
  the macOS bundle name and menus, the Windows installer, winget manifests
  (`GearheadCAM.GearheadCAM`), Linux package descriptions, the HTTP user
  agent (`GearheadCAM/<version>`), PDF and SVG creator fields, and every
  document in `docs/`.
- All translations (30 languages, `app/translations/*.ts`), with their source strings
  changed in step with the code so that no translation is lost.
- The stored application name (settings, data folders, temporary folders,
  the install folder `GearheadCAM`), the macOS bundle identifier and the
  organization domain.
- The icon (`app/branding`).
- The tests' expectations of all of the above.

**Kept**, on purpose, so that the code still builds the same way and
upstream MitCad changes can be merged with little friction:

- Code identifiers: the C++ namespace `mitcad::`, the Rust crates
  `mitcad-*`, classes such as `MitCadCloud`, CMake variables and
  environment variables `MITCAD_*`. The rename never touched code, only
  strings and comments (it ran with a lexer).
- Executable and library file names: `mitcad`, `mitcad-cli`,
  `mitcad-render`, `mitcad-updater`, `mitcad-thumbnails.dll`, the source
  file names (`mitcad_*.ts`, `mitcad.svg`, …) and the package names of the
  Linux `.deb`/`.rpm`.
- On-disk and protocol identifiers that existing files and integrations
  depend on: the `"format": "mitcad"` key inside designs, the project folder
  `.mitcad/`, the `mitcad://` link scheme, the MIME type
  `application/x-mitcad`, the MCP server id `mitcad`, the `.mitcad-ui` test
  scripts.
- MitCad's copyright line in [LICENSE](LICENSE), as the MIT license
  requires, with Gearhead CAM's added.

Renaming the executables, crates or MIME type is possible, but it touches
thousands of build files and tests and breaks file associations of
existing installs; do it as a separate, fully tested change.

---

## Tests

```bash
tools/check-all.sh          # scoped: what your changes touch
tools/check-all.sh --full   # everything, as before a release
```

runs the warning-free build, `cargo fmt`/`clippy`, dependency checks and
the ctests, corpus tests and UI tests (on a hidden Xvfb display). Details,
the Windows and macOS tests and the corpus setup:
[docs/development.md](docs/development.md#the-check-script).

Tests touched by Gearhead CAM: `color_roles` and `icon_colours` (the
palette), `desktop_entry_types` and `file_formats` (the `.ghcam` type in
the packaging and dialogs), `agent_folders` (`DesignN.ghcam`),
`repo.winget-manifests`, the conversation tests of `core/vcs`,
`core/cloud` and `core/model-tests`, and the UI tests that check the names
of newly made designs (`Untitled.ghcam`, `Design1.ghcam`, …).

---

## Repository layout

| Directory | Contents |
|---|---|
| `core/model` | Rust model: document, timeline, features, sketches, naming, recompute, design file, JSON API |
| `core/solver` | 2D sketch constraint solver |
| `core/cam` | CAM: operations, toolpaths, turning, post-processors (`core/cam/src/post`) |
| `core/f3d*`, `core/asm`, `core/dump`, `core/freecad`, `core/import*`, `core/zip` | `.f3d` and FreeCAD readers and the history import |
| `core/ipt`, `core/solidcraft`, `core/3dm`, `core/dwg`, `core/ifc`, `core/rvt`, `core/sldprt`, `core/pcb`, `core/gltf` | Readers of the other formats |
| `core/dxf`, `core/3mf`, `core/usdz` | DXF, 3MF and USDZ |
| `core/vcs`, `core/update`, `core/cloud`, `core/mcp` | Version history in git, automatic updates, the online services, the MCP server and AI chat |
| `core/ffi`, `core/cpp`, `core/ffi-staticlib` | CXX bridges between Rust and C++ |
| `geometry` | C++ facade over OCCT |
| `app` | Qt application ([app/COMMANDS.md](app/COMMANDS.md)); `app/framework/Theme.cpp` is the palette, `app/framework/DesignSuffix.hpp` the design extension, `app/branding` the icon |
| `packaging` | Installers, desktop integration, winget manifests, the update key |
| `tools` | `mitcad-cli`, UI tests, dev environment scripts, packaging scripts |
| `docs` | [Architecture](docs/architecture.md), [development](docs/development.md), [user guide](docs/user-guide.md), [CAM](docs/cam.md), [updates](docs/updates.md), [rendering](docs/rendering.md), [UI conventions](docs/ui-conventions.md) |
| `third_party` | Third-party files with their own licenses |

---

## Status and known gaps

Gearhead CAM is as mature as the MitCad release it is based on (0.93.0):
solid modeling, sketches, assemblies with joints, analysis, CAM with
simulation, the file formats of the user guide and project version
history work. Known gaps inherited from MitCad: direct modeling without a
history, and some loft combinations. CAM output is experimental.

---

## FAQ

**Can I keep using my `.mitcad` files?** Yes. They open, save and link as
before, and stay `.mitcad` unless you choose Save As `.ghcam`.

**Can MitCad and Gearhead CAM be installed at the same time?** Yes on
Windows and macOS: they use different install folders, settings, data
folders and bundle identifiers. On Linux the AppImages coexist; the
`.deb`/`.rpm` packages still share the `mitcad` package name and file
paths, so install only one of those.

**Why does the executable still say `mitcad`?** See
[What was renamed and what was kept](#what-was-renamed-and-what-was-kept).

**Can RTX cards render faster with OptiX?** Gearhead CAM does not ship
OptiX (its license does not fit open-source distribution), but you can
build an OptiX render worker for your own machine with the SDK from NVIDIA
and pick it in Preferences › Display › Render worker
([docs/rendering.md](docs/rendering.md#building-an-optix-worker-yourself)).

---

## License and credits

MIT ([LICENSE](LICENSE)). Qt and OCCT are LGPL and linked dynamically.
License policy: [docs/development.md](docs/development.md#licence-policy).

Gearhead CAM is built on MitCad by the MitCad contributors; their copyright
notice is kept in [LICENSE](LICENSE). Third-party components keep their
own licenses in `third_party/`.
