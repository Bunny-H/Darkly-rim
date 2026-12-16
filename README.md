# Darkly-rim

English | [简体中文](README_zh.md)

> **Personal fork of [Bali10050/Darkly](https://github.com/Bali10050/Darkly)** — keeping Darkly's native Qt6 style, window decoration, and animations intact while adding a subtle window outline that smoothly shifts color when hovering over titlebar buttons (inspired by [Klassy](https://github.com/paulmcauley/klassy)).
>
> Looking for the original upstream project, Flatpak bundles, or pre-built packages? Please visit **[Bali10050/Darkly](https://github.com/Bali10050/Darkly)**.

---

## What's Added in Darkly-rim

- **Subtle Base Window Outline**: Draws a clean, GPU-accelerated rounded outline around windows via KWin's native `KDecoration3::BorderOutline` API (works even with **No Borders** enabled, and adapts cleanly to window focus, rounded corners, and tiled screen edges).
- **Smooth Hover-Colorized Rim**: Hovering over the titlebar control buttons smoothly transitions the outline's color and thickness using Darkly's own `InOutQuad` animation curve and duration — including seamless mid-animation transitions when sliding directly between buttons.
  | Button | Default Hover Color |
  | :--- | :--- |
  | **Close (`×`)** | Coral Red `#f2555a` |
  | **Maximize / Restore (`□`)** | Warm Yellow `#f5c542` |
  | **Minimize (`−`)** | Sky Blue `#4ea8ff` |
- **Dedicated `Outline` Settings Tab**: Open **System Settings → Colors & Themes → Window Decorations → Darkly → Configure → Outline** to customize:
  - Toggle subtle base window outline, opacity, and thickness (`px`)
  - Toggle hover button outline colorization, opacity, and thickness (`px`)
  - Custom colors for Close, Maximize, and Minimize buttons
- **Multi-language UI**: English (default), Simplified Chinese (`zh_CN`), Traditional Chinese (`zh_TW`), Japanese (`ja`), Korean (`ko`), German (`de`), and French (`fr`).

---

## Requirements

- KDE Plasma 6 with **KDecoration3 >= 6.6.0** (required for `KDecoration3::BorderOutline`; older versions compile with the Outline tab disabled).
- Qt6 / KDE Frameworks 6 build dependencies (same as upstream Darkly).

---

## Installation

### Arch Linux / CachyOS / Arch-based (Recommended)

A ready-to-use `PKGBUILD` is included under [`arch/`](arch/PKGBUILD). It installs as `darkly-rim-git` (`provides=('darkly')`, `conflicts=('darkly')`), so regular `pacman`/`paru` updates won't overwrite your build:

```bash
git clone https://github.com/Bunny-H/Darkly-rim.git
cd Darkly-rim/arch
makepkg -si
```

### Manual Build (Qt6 / Other Distros)

Install the Qt6 / KF6 build dependencies for your distribution (see [upstream Darkly's README](https://github.com/Bali10050/Darkly#manual) for per-distro package lists), then run:

```bash
git clone https://github.com/Bunny-H/Darkly-rim.git
cd Darkly-rim
./install.sh QT6
```

Or build manually with CMake:

```bash
cmake -B build -S . \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=/usr \
  -DBUILD_QT6=ON \
  -DBUILD_QT5=OFF \
  -DBUILD_TESTING=OFF \
  -DKDE_INSTALL_USE_QT_SYS_PATHS=ON
cmake --build build -j"$(nproc)"
sudo cmake --install build
```

### Applying the Decoration

1. Go to **System Settings → Colors & Themes → Window Decorations** and select **Darkly**.
2. Click the **Configure** icon on Darkly and open the **Outline** tab to tweak colors, opacity, and thickness.
3. If you upgraded from an already-loaded `darkly` installation and don't see the new outline right away, **log out and log back in** so KWin loads the updated decoration plugin.

> [!TIP]
> Pairing **No Borders** (or **No Side Borders**) with the subtle base outline gives the cleanest frosted-glass rim look.

---

## Syncing with Upstream Darkly

```bash
git remote add upstream https://github.com/Bali10050/Darkly.git
git fetch upstream
git merge upstream/main
cd arch && makepkg -si
```

---

## Credits & License

- Upstream project: **[Bali10050/Darkly](https://github.com/Bali10050/Darkly)** (forked from Lightly / KDE Breeze).
- Hover-colored window outline concept inspired by **[Klassy](https://github.com/paulmcauley/klassy)**.
- Licensed under **GPL-2.0-or-later** (see [`COPYING`](COPYING)).
