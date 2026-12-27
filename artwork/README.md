# Making Space Wind Dark

The courier, swallow and mail boat return from
[Space Wind Light 1.3.1](https://github.com/priard/omarchy-theme-spacewind-light/tree/b1c621be96a1bd192251175c972c7030f0e87143).
Each panorama revisits a daylight drawing from that collection. The new
illustrations follow the same route through a storm, a glowing marsh
and a hangar overlooking a wreck. Each scene has three compositions.

| Source artwork | Source pixels | Displays |
| --- | ---: | --- |
| [Panoramas](masters) | 2172 × 724 | 32∶9, 32∶10, ultrawide |
| [Desktop](academy) | 1448 × 1086 | 16∶9, 16∶10, 3∶2, 4∶3 |
| [Portraits](portraits) | 941 × 1672 | 9∶16 |

The exported wallpapers are enlargements. [scale.sh](scale.sh) runs
Real-ESRGAN x4plus-anime at 4×. The [print pass](print.cpp) mixes
12% of the bicubic enlargement back in for brush texture. It keeps
the crescent above the sails in the panorama and the courier’s boots
inside the desktop frame. It crops to the exact aspect ratio of each
panel and saves the continuous-tone WebP to `build/continuous/`.

Night Post uses [eight additional paintings](details), including the
five-sail rotor and the entire mail boat. The [placement pass](night-post.hpp)
fits these to each composition at 4× before cropping. It blends the borders
in open sky, foliage and water. The intermediate for Night Post is lossless
to preserve the window frames and the lines between glass panels. Spore Tide
and Last Beacon use quality 96.

## Printing the night scenes

The [Bayer pass](bayer.mjs) uses a shared palette of 32 inks. There are
separate ramps for the blue clouds and the turquoise marsh, with warm
inks for brass, skin, the red eyes and lamplight. Six bits per channel
in the lookup table keep the subtle steps between the darkest blues.

Each RGB bin selects a pair of inks. An 8 × 8 Bayer matrix sets their
proportions. The pattern uses 2 × 2 pixel cells on displays with a
short edge of at least 2000 pixels and single pixels on smaller displays.
The exporter applies the pattern at the final size, saves lossless WebP,
then decodes the file and checks every pixel. A tight crop may leave
out an ink. All three full panoramas use 32.

For Night Post the exporter also samples a ring around the windmill hub
in the decoded print. Five separate arcs of lit cloth must be visible.
The 21∶9 crops leave the entire mill outside the left edge.

To rebuild, install a C++20 compiler, pkg-config, OpenCV 4 or 5, libwebp,
Node.js, ImageMagick 7 and Real-ESRGAN. Put `realesrgan-ncnn-vulkan`
on your path or set `REALESRGAN` to the executable. It looks for the
x4plus-anime weights in the adjacent `models/` directory, which you
can override with `MODELS`. Run from the repository root.

```sh
artwork/render.sh --all
node artwork/preview.mjs
```

Omit `--all` for just the first size in each row of [frames.tsv](frames.tsv).
The [picker cover](../preview.png) uses the desktop painting and
[moon and sails](mark.svg). Rebuilding it needs rsvg-convert, Inter and
Source Serif 4 Display. The side margins allow the theme selector to crop
and skew the edges while keeping all three words visible.

The [desktop preview](../docs/desktop.webp) combines captures from a
headless Sway session with Night Post. Foot uses Geist Mono and the
generated palette. Neovim runs Aether. The example code, shell prompt,
window positions and borders were staged for the preview.

## Motion

The [renderer](flight.cpp) projects curved filaments around a rotating
spore head. Glows vary with the spin. A simulated updraft takes spores
above the courier and their light dims as they pass in front of her.
Each path wraps off screen and completes whole cycles of drift and spin
over the loop. The intro fades the spores before the still takes over.

```sh
artwork/motion.sh --all
```

This step needs Qt 6 Gui with WebP support, pkg-config, C++20 and FFmpeg
with 10-bit libx265. Both HEVC Main 10 clips are silent. Omit `--all`
to skip the separate 7680 × 2160 versions.

| Clip | Included size | Rate | Frames |
| --- | ---: | ---: | ---: |
| Night Post | 5120 × 1440 | 60 fps | 270 |
| Spore Drift | 3840 × 1080 | 30 fps | 540 |

## Verification and packages

```sh
artwork/check-colors.py
artwork/check.sh
```

The first check needs Python 3.11 or later. It tests terminal colors,
selection, focus borders and shell controls. A white backdrop represents
the worst case for light text over a translucent surface. All thresholds
apply before rounding.

The second check uses a temporary home and a headless Omarchy session.
It needs Bash, Omarchy 4.6.3, ImageMagick, Node.js, FFmpeg and jq. It
compares the panoramas with the source paintings and verifies the picker,
generated configs, first background and intro selection. The still-image
inspector uses a poster frame from Spore Drift and writes `build/desktop.png`.
FFmpeg checks the real clips separately, including the intro handoff and
the change in luma across the loop boundary.

After committing the runtime files and VERSION, run `artwork/package.sh`
to create, extract and verify the compact theme archive. After both
`--all` builds, run `artwork/packs.sh` with zip, unzip and webpinfo
installed. It checks all 78 wallpapers, tests nine ZIPs and exports
Night Post as a full-size PNG. The archives and SHA-256 checksums go
to `build/releases/`.
