![Space Wind Dark for Omarchy. A courier raises a lantern above a stormy bay.](docs/cover.webp)

**Space Wind Dark** is a night theme for [Omarchy](https://omarchy.org/).
The courier and swallow from [Space Wind Light](https://github.com/priard/omarchy-theme-spacewind-light)
are on the last route of the night. A brass lantern guides the mail boat
through a storm. Beyond the headland, a row of red lights moves against the tide.

The luminous forest, giant insects and wind-driven aircraft are a tribute to
*Nausicaä of the Valley of the Wind*. The three scenes share a 32-color
palette and an 8 × 8 Bayer pattern.

[Install](#install) · [Wallpapers](#wallpapers) · [Colors](#colors) · [Motion](#motion) · [Release 1.0.2](https://github.com/priard/omarchy-theme-spacewind-dark/releases/tag/v1.0.2)

![Neovim and Foot in midnight blue, with the courier and mail boat between them.](docs/desktop.webp)

## Install

Tested with Omarchy 4.6.3. The folder name gives the theme its own
**Space Wind Dark** entry alongside Light. Run the first command to
add it to the picker and the second to switch.

```sh
git clone https://github.com/priard/omarchy-theme-spacewind-dark.git \
  "$HOME/.config/omarchy/themes/space-wind-dark"
omarchy theme set "Space Wind Dark"
```

Open the picker with **Ctrl + Shift + Super + Space** and look for the
[moon and sails](preview.png). Cycle the scenes with `omarchy theme bg next`.

<details>
<summary>Install just the theme from the compact archive</summary>

Download the [theme archive](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2.tar.gz)
and its [checksum](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2.tar.gz.sha256).
From the download folder, verify and extract into a fresh directory.

```sh
dest="$HOME/.config/omarchy/themes/space-wind-dark"
sha256sum -c space-wind-dark-1.0.2.tar.gz.sha256 &&
  mkdir -p "$HOME/.config/omarchy/themes" &&
  mkdir "$dest" &&
  tar -xzf space-wind-dark-1.0.2.tar.gz --strip-components=1 -C "$dest"
```

The archive includes the panoramas, videos, picker cover, palette, shell,
keyboard color and text art. The sources, alternate frames and offline
gallery are in the Git checkout.

</details>

<details>
<summary>Update a Git installation or use the native installer</summary>

With Space Wind Dark active, update the recommended checkout with

```sh
git -C "$HOME/.config/omarchy/themes/space-wind-dark" pull --ff-only &&
  omarchy theme refresh
```

The native installer in Omarchy 4.6.3 derives `theme-spacewind-dark` from
the repository name. It replaces that directory, applies the theme
immediately and displays **Theme Spacewind Dark**. Use only one
installation method to avoid duplicate entries.

```sh
omarchy theme install https://github.com/priard/omarchy-theme-spacewind-dark.git
```

</details>

## Wallpapers

![A lantern above the bay, luminous fungi over still water and a plane sheltered from the storm.](docs/valley.webp)

- **[Night Post](backgrounds/1-night-post.webp)** · A light on the cliff answers three in the cabin. Something far larger follows the boat.
- **[Spore Tide](backgrounds/2-spore-tide.webp)** · Beneath the glowing canopy the courier lays down her oar. A blue spore drifts into reach.
- **[Last Beacon](backgrounds/3-last-beacon.webp)** · Rain drums on the hangar roof. Lightning reveals the ribs of an old airship above the clouds.

The theme ships with **7680 × 2160** panoramas.
[Download Night Post as a PNG](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-night-post-7680x2160.png)
or choose a pack to match your screen. The raster is applied at each
display size to keep the dots sharp. Each ZIP includes all three scenes.

| Download all three scenes | Resolutions in the ZIP |
| --- | --- |
| [32∶9](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-32x9.zip) | 7680 × 2160, 5120 × 1440, 3840 × 1080 |
| [32∶10](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-32x10.zip) | 7680 × 2400, 3840 × 1200 |
| [Ultrawide](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-21x9.zip) | 5120 × 2160, 3840 × 1600, 3440 × 1440, 2560 × 1080 |
| [16∶9](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-16x9.zip) | 5120 × 2880, 3840 × 2160, 2560 × 1440, 1920 × 1080 |
| [16∶10](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-16x10.zip) | 4608 × 2880, 3840 × 2400, 2880 × 1800, 2560 × 1600, 1920 × 1200 |
| [3∶2](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-3x2.zip) | 4320 × 2880, 3000 × 2000 |
| [4∶3](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-4x3.zip) | 3840 × 2880, 2732 × 2048, 2048 × 1536 |
| [9∶16](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-9x16.zip) | 2160 × 3840, 1440 × 2560, 1080 × 1920 |

[Checksums for all packs](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-packs.sha256) · [Browse individual editions](editions)

Each scene has a panorama, a desktop painting and a separate vertical
composition. The eight packs cover 26 display sizes and contain 78 lossless
WebP files in total. The [artwork notes](artwork/README.md) give the
original painting sizes and enlargement method.

![Portraits of the courier under a crescent moon, a glowing forest canopy and the hangar rafters.](docs/portrait.webp)

To use a frame from a pack, extract the ZIP and run the following from the
folder containing the resolution directories. Adjust the size and file
name to match your display.

```sh
omarchy theme bg set "$PWD/3440x1440/2-spore-tide.webp"
```

Open [the gallery](docs/index.html) locally from a checkout. Choose a scene
and frame, then press **1∶1** to inspect the pattern. **Full scene**
returns to the fitted view. The images work offline. Downloads use GitHub.

<details>
<summary>Inspect the mill, hillside cottages, mail boat and lantern</summary>

These crops come straight from the 7680 × 2160 print. Open an image
at full size to see the stitching on the sails and the window frames.

![Five canvas sails above the keeper’s stone cottage.](docs/mill.png)

![A row of dark tiled roofs and warm windows along the hillside.](docs/terrace.png)

![A pilot in a glazed cabin steers the wooden mail boat.](docs/ship.png)

![Bayer dots shade a brass lantern and the courier’s sleeve.](docs/detail.png)

</details>

## Colors

![Terminal colors 0 through 15, with contrast measurements for text, selection, accent and the faintest ANSI color.](docs/palette.png)

The [palette](colors.toml) picks up the blue of the storm, the turquoise
of the spores and the amber of the lantern. A turquoise to periwinkle
border marks the active window. Opaque [shell surfaces](shell.toml) keep
the wallpaper out of text areas. Supported keyboards use a
[turquoise backlight](keyboard.rgb).

| Pair | Contrast |
| --- | ---: |
| Body text on midnight blue | 14.86∶1 |
| Selected text in Foot | 11.10∶1 |
| Midnight blue on turquoise | 12.07∶1 |
| Lowest of ANSI slots 1–15 on midnight blue | 7.62∶1 |
| Lowest syntax color on selection | 4.96∶1 |
| Lowest focus gradient sample on midnight blue | 8.17∶1 |

The [contrast check](artwork/check-colors.py) uses the
[WCAG relative luminance formula](https://www.w3.org/TR/WCAG22/#dfn-contrast-ratio).
The figures cover these color pairs. Transparency and app-specific
overrides can change the result.

Omarchy generates colors for Foot, Kitty, Ghostty, Alacritty, Neovim,
VS Code and T3 Code. Choose **Omarchy** in T3 Code to follow the desktop
palette.

## Motion

The [Night Post intro](backgrounds/intros/1-night-post.mp4) carries spores
across the cliff for 4.5 seconds at 60 fps. It ends on the first panorama
when Omarchy background intros and Hyprland animations are enabled.
[Spore Drift](backgrounds/4-spore-drift.mp4) loops over the marsh for
18 seconds at 30 fps. Both clips are silent. Only the stills retain the
exact 32-color palette.

The included clips are 5120 × 1440 and 3840 × 1080 respectively. A
[7680 × 2160 motion pack](https://github.com/priard/omarchy-theme-spacewind-dark/releases/download/v1.0.2/space-wind-dark-1.0.2-motion-32x9.zip)
is available for systems that can decode 10-bit HEVC at that resolution.

With the theme active, the first command starts the loop and the second
returns to the still marsh.

```sh
omarchy theme bg set "$HOME/.local/state/omarchy/current/theme/backgrounds/4-spore-drift.mp4"
omarchy theme bg set "$HOME/.local/state/omarchy/current/theme/backgrounds/2-spore-tide.webp"
```

## Extras

The [moon and sails](artwork/mark.svg) also come as text art for
[About](extras/about.txt) and the [screensaver](extras/screensaver.txt).
These are optional. To try the screensaver once with the theme active, run

```sh
omarchy launch screensaver force --effect beams \
  --input "$HOME/.local/state/omarchy/current/theme/extras/screensaver.txt"
```

[Artwork and verification](artwork/README.md) · [Changelog](CHANGELOG.md) · [Space Wind Light](https://github.com/priard/omarchy-theme-spacewind-light)
