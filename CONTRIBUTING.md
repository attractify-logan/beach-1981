# Contributing to Beach, 1981

You don’t need an FM-1 or a compiler to help. A good listening comparison can be as useful as a patch.

## Report something you heard

[Search the issues](https://github.com/attractify-logan/beach-1981/issues) first. If it’s new, [open an issue](https://github.com/attractify-logan/beach-1981/issues/new) with the release or commit, the instrument you used (FM-1, emulator or web keyboard), and the shortest sequence of controls and notes that reproduces it. Include what you expected and what happened instead. For browser reports, include the browser and OS.

For a PS-20 comparison, start in **1981** mode with the **PS-20** kit. Match the register, tempo and sustain settings. Tell us where the difference is easiest to hear: the attack, the pitch as a note fades, or a particular beat in the bar. If you can, link a short dry recording you made and have permission to share. Please don’t upload commercial tracks, sample packs or factory banks.

If you’re proposing a new control or changing a button combination, describe how you’d play it on the physical FM-1 before implementing it. Someone may be using that button with one hand while holding a chord with the other.

## Build and listen

Fork the repository, clone your fork and create a branch from `main`. Use Apple Silicon macOS or x86-64 Linux with Git, Make, compiler tools and [uv](https://docs.astral.sh/uv/). From the repository root:

```sh
make setup
make play
```

Setup fetches the pinned fm1-base toolchain. Open the [keyboard](http://127.0.0.1:1981/) or [FM-1 emulator](http://127.0.0.1:1981/emu/). Stop the server with Ctrl+C and run `make play` again after changing firmware or web files. You don’t need to flash a device to contribute.

## Where to make a change

| Area | Source | How to check it |
| --- | --- | --- |
| Voices, drums, effects and accompaniment | `app/engine.c`, `waves.py` | `make test` runs the panel script and audio checks. For timing or sound changes, cover the affected case in `tests/panel.txt` or `tests/audio.py`. |
| FM-1 controls and screen | `app/app.c`, `app/app.h` | `make test` writes screenshots to `app/build/host/`. Try the same gestures in the emulator. |
| Boot artwork | `app/lights.png`, `app/zebra.png`, `app/splash.png` | Keep each image 240 × 240 with palette indices 0–15. The title uses 11–15 for the ink. Check all three scenes and play a key during each one to test skipping. |
| Browser panels | `web/`, `app/web/emu/` | Use `make play`. Check typing shortcuts and mouse controls in the affected panel. |
| Player instructions | [manual/README.md](manual/README.md), `manual/print.css` | Run `make manual` with Pandoc and WeasyPrint. Review the PDF for clipped text and missing images. |

Edit the sources, not `.base/`, `app/build/`, `app/tables.h` or `app/splash.h`. The build generates `firmware.json` from `app/fm1.toml`; The Firmware Hub reads `fmhub.json` separately.

## Open a pull request

Keep each PR focused on one change. Explain what a player will notice, how to try it, and what you checked. Include a screenshot for display changes or a short listening comparison for sound changes. Update the manual if controls change.

For firmware changes, run `make all` to test and build the host, browser and device versions. Start Docker or Podman first on macOS. Say which checks passed and whether you tried it on hardware. If you couldn’t run a check, say which one and why. Don’t commit local firmware packages or private device data.

Contribute only work you can share under the project’s [MIT license](LICENSE). Credit third-party material and preserve its license notices.
