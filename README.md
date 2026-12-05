<p align="center">
  <img src="docs/screenshots/shrek-title.png" alt="Shrek Movie GBA Video title menu running in ShrekGBAVideoRecomp" width="720">
</p>

<h1 align="center">ShrekGBAVideoRecomp — Shrek, Recompiled</h1>

> _This recompilation is a **byproduct of developing
> [gbarecomp](https://github.com/mstan/gbarecomp)** — the games (and, apparently,
> movies) are the proving ground; the framework is the goal._

Static recompilation of **Shrek Movie** (Game Boy Advance Video, USA) to native
PC, built on [`gbarecomp`](https://github.com/mstan/gbarecomp) with the shared
[`recomp-ui`](https://github.com/mstan/recomp-ui) launcher.

> ### Status — playable
>
> Shrek boots, reaches the menu, and plays the movie in a responsive native PC
> window.

---

## Shreknicalities

This is a **64 MiB GBA Video Movie Pak**, twice the normal GBA ROM address
window. Its Matrix Memory cartridge controller pages compressed video data
through a small aperture. `gbarecomp` models that mapper natively, allowing the
player to reach the cartridge's second 32 MiB half.

The Movie Pak also copies and updates parts of its player while the film runs.
`gbarecomp` recompiles the stable BIOS and cartridge code ahead of time, then
safely follows the changing player code from live memory during playback. The
result preserves the original Movie Pak's behavior without freezing the host
window.

Generated translation is intentionally omitted from Git because it derives from
the copyrighted ROM; the build tools regenerate it from your own dump.

## Required inputs

| Input | Local path | SHA-1 |
|---|---|---|
| Shrek Movie (USA, `MSKE`, revision 5) | `roms/shrek_movie_usa.gba` | `2dedea86ec289a0e31089299613d9f74cca03609` |
| Game Boy Advance BIOS | `gbarecomp/bios/gba_bios.bin` | `300c20df6731a33952ded8c436f7f186d25d3492` |

The runtime refuses unrecognized inputs. This repository contains neither file;
you must supply your own legally dumped cartridge image and BIOS.

## Quick start

1. Clone this repository with its submodules.
2. Place the verified ROM and BIOS at the paths above.
3. Build using the instructions below.
4. Run `build/ShrekMovieRecomp.exe`.
5. Press **A** on **Play**, because we have somehow recompiled a movie.

`recomp-ui` provides the pre-boot launcher and in-game settings. It remembers
your local ROM and BIOS selections after the first launch.

## Controls

| GBA button | Keyboard |
|---|---|
| D-Pad | Arrow keys |
| A / B | X / Z |
| L / R | C / V |
| Start | Enter |
| Select | Right Shift |

Save states use **Shift+F1–F9** to save and **F1–F9** to load.

## Building from source

Initialize the pinned engine, front end and their nested dependencies:

```sh
git clone --recurse-submodules https://github.com/mstan/ShrekGBAVideoRecomp.git
cd ShrekGBAVideoRecomp
```

Use Python 3.11+, CMake, Ninja, a C++20 compiler and SDL2/OpenGL development
libraries. Windows builds use the MSYS2 MinGW64 toolchain. The engine's shared
entry point validates the original inputs and pins, then generates guest code
inside the build tree and builds the title:

```sh
python gbarecomp/tools/consumer_build.py --project-root . --rom <original.gba> --bios <gba_bios.bin> --build-dir build --profile quick --jobs 2
```

Supply the supported original ROM listed in `baserom.md` or the title config.
The original file remains unchanged. The engine selects its native execution
and rendering paths by default; LLE is a separate named engine build.

To create a distributable from the default branch, use the shared release
build and packager:

```sh
python gbarecomp/tools/consumer_build.py --project-root . --rom <original.gba> --bios <gba_bios.bin> --build-dir build-release --profile release --package --jobs 2
```

Packaging checks the release profile and stages the shared runtime, front end,
licenses and title-owned data described by `release.json`. Original inputs,
ROM-derived source, saves, caches and local paths stay out of the package.



## License

For this project's code covered by the [PolyForm Noncommercial License](LICENSE),
[PERMISSIONS.md](PERMISSIONS.md) grants standing permission for voluntary
donations, sponsorships, and advertising revenue, including support for broader
development initiatives. Payment must not buy access to the software, games
built with it, or their updates, features, or game content, including early access.

Matthew Stanley has authority from the relevant copyright holders to grant
these permissions for the project's PolyForm-covered code. Third-party
components and code explicitly licensed under other terms retain those terms.

PolyForm Noncommercial 1.0.0 — see [`LICENSE`](LICENSE). Third-party
components retain their own licenses.

## Legal

This project contains **no ROM, Nintendo BIOS, decoded movie frames, audio, or
other cartridge content**. You must supply your own legally dumped inputs.

Shrek and related names and artwork are trademarks or copyrights of their
respective owners. Nintendo and Game Boy Advance are trademarks of Nintendo.
This project is an unaffiliated, non-commercial preservation and research
effort.

---

Built with [`gbarecomp`](https://github.com/mstan/gbarecomp), because the Game
Boy Advance was the best platform Shrek was released on.
