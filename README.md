# DigiPossum — CYD virtual pet (starter project)

Target: ESP32-2432S028R 2.8-inch CYD (ILI9341 + XPT2046), landscape 320×240.

This repository is a **starter source project, not yet a verified flash release**.
The screen orientation is explicitly set to landscape (`setRotation(1)`). The
touch calibration values are provisional and may need adjustment for the exact
CYD revision.

## What is included
- Pixel-art opossum named Pickles
- Snack, Pet, and Nap touch buttons
- Basic hunger, mood, and energy values
- PlatformIO build configuration
- GitHub Actions workflow that builds firmware and publishes the ESP Web Tools
  installer files to GitHub Pages

## First build
A push to `main` runs the build workflow. After it succeeds, enable GitHub Pages
with **Deploy from a branch** or use the Actions deployment if configured below.
The intended installer page is `https://ldsconvert.github.io/DigiPossum/`.

## Important
Do not flash this as a finished release until the GitHub Actions build succeeds
and touch direction/calibration have been tested on the actual board.
