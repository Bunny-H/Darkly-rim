# Darkly-rim

English | [简体中文](README_zh.md)

> **Personal fork of [Bali10050/Darkly](https://github.com/Bali10050/Darkly)** — coexists side-by-side with upstream Darkly under its own **`Darkly-rim`** namespace, adding customizable hover-colored window outlines (inspired by [Klassy](https://github.com/paulmcauley/klassy)) and configurable Plasma Start Menu / System Tray / Panel transparency and adaptive Gaussian blur.
>
> Looking for the original upstream project, Flatpak bundles, or pre-built packages? Please visit **[Bali10050/Darkly](https://github.com/Bali10050/Darkly)**.

---

## What's Added in Darkly-rim

- **Clean Side-by-Side Coexistence with Upstream `Darkly`**: Installs under its own `Darkly-rim` / `darkly-rim` / `org.kde.darklyrim` identifiers (`styles/darkly-rim6.so`, `org.kde.darkly-rim.so`, QQC2 style `org.kde.darklyrim` + Kirigami platform plugin `org.kde.darklyrim.so`, KWin effect `darklyRimFloatingTitlebar.so`, Plasma theme `darkly-rim`, color scheme `Darkly-rim`, launcher `darkly-rim-settings6`, config `~/.config/darkly-rimrc`, and dedicated D-Bus channels). You can install both upstream `Darkly` and `Darkly-rim` at the same time with zero file or config conflicts.
- **Native Qt Quick Controls 2 (QQC2) & Kirigami Style (`org.kde.darklyrim`)**: Automatically replaces KDE's `org.kde.desktop` bridge with Darkly's native QQC2 style whenever **Darkly-rim** is active — giving QML/Kirigami apps (System Settings, Discover, NeoChat, Haruna, etc.) native Darkly rendering, translucent popup blur, display-refresh-rate `QQuickWidget` animations, and live sync with `~/.config/darkly-rimrc`.
- **Configurable Plasma Transparency & Adaptive Gaussian Blur**: Open **System Settings → Colors & Themes → Application Style → Darkly-rim → Configure → Plasma** (or run `darkly-rim-settings6`) to customize the `Darkly-rim` Plasma theme:
  - Toggle transparency and Gaussian blur for **Start Menu (Kickoff)**, **System Tray**, **Plasma popups**, and optionally **Panel** and **Tooltips**
  - **Adaptive maximized opacity**: set a lighter translucent Gaussian blur when no window is maximized, and automatically switch to a separate opacity (still keeping Gaussian blur behind, or 100% opaque if desired) when a window is maximized
  - Adjustable normal opacity, maximized opacity, Plasma background contrast effect, and an opt-in KWin global blur strength (`1–15`) slider
  - **Zero theme pollution**: overrides are written strictly under `~/.local/share/plasma/desktoptheme/darkly-rim/` and never affect Breeze, upstream `Darkly`, or any other Plasma theme
- **Refined Plasma Notification & Popup Headers (`plasmoidheading.svg`)**: Includes a native `PlasmoidHeading` theme graphic with a soft top-down glass highlight gradient and a **2px recessed track** directly behind Plasma's notification timeout progress bar — keeping both timed and resident/no-progress notifications visually balanced — along with a mirrored footer bar and 1px divider for the Start Menu (Kickoff), System Tray, and other Plasma popups.
- **Subtle Base Window Outline**: Draws a clean, GPU-accelerated rounded outline around windows via KWin's native `KDecoration3::BorderOutline` API (works even with **No Borders** enabled, and adapts cleanly to window focus, rounded corners, and tiled screen edges).
- **Smooth Hover-Colorized Rim**: Hovering over the titlebar control buttons smoothly transitions the outline's color and thickness using Darkly's own `InOutQuad` animation curve and duration — including seamless mid-animation transitions when sliding directly between buttons.
  | Button | Default Hover Color |
  | :--- | :--- |
  | **Close (`×`)** | Coral Red `#f2555a` |
  | **Maximize / Restore (`□`)** | Warm Yellow `#f5c542` |
  | **Minimize (`−`)** | Sky Blue `#4ea8ff` |
- **Dedicated `Outline` Settings Tab**: Open **System Settings → Colors & Themes → Window Decorations → Darkly-rim → Configure → Outline** to customize:
  - Toggle subtle base window outline, opacity, and thickness (`px`)
  - Toggle hover button outline colorization, opacity, and thickness (`px`)
  - Custom colors for Close, Maximize, and Minimize buttons
- **Multi-language UI**: English (default), Simplified Chinese (`zh_CN`), Traditional Chinese (`zh_TW`), Japanese (`ja`), Korean (`ko`), German (`de`), and French (`fr`).

---

## Requirements

- KDE Plasma 6 with **KDecoration3 >= 6.6.0** (required for `KDecoration3::BorderOutline`; older versions compile with the Outline tab disabled).
- **KWin >= 6.7** (optional, required to build the floating titlebar KWin effect; pass `-DWITH_KWIN_EFFECT=OFF` on older KWin versions).
- **Qt >= 6.8** & **KDE Frameworks >= 6.14** (required for the native Qt Quick Controls 2 style; pass `-DWITH_QQC2_STYLE=OFF` on older distros).
- Qt6 / KDE Frameworks 6 build dependencies (same as upstream Darkly).

---

## Installation

### Pre-built Packages (GitHub Releases)

Automated Qt6 packages for **Arch Linux** (`.pkg.tar.zst`), **Fedora** (`.rpm`), **openSUSE Tumbleweed** (`.rpm`), **Debian** (`.deb`), and **Ubuntu / Kubuntu** (`.deb`) are available on the **[Releases](https://github.com/Bunny-H/Darkly-rim/releases)** page.

### Arch Linux / CachyOS / Arch-based (Build from Source)

A ready-to-use `PKGBUILD` is included under [`arch/`](arch/PKGBUILD). It installs as `darkly-rim-git` and coexists cleanly alongside upstream `darkly` without package conflicts:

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

### Applying Darkly-rim

1. Select **Darkly-rim** in **System Settings → Colors & Themes** under **Application Style**, **Window Decorations**, **Plasma Style**, and (optionally) **Colors**.
2. Click **Configure** on **Darkly-rim** in **Window Decorations** (or run `darkly-rim-settings6`) and open the **Outline** tab to tweak window outline colors, opacity, and thickness.
3. Open the **Plasma** tab in **Darkly-rim** Widget Style settings (`darkly-rim-settings6`) to enable transparency and Gaussian blur, and configure normal vs. maximized opacity for the Start Menu, System Tray, Panel, and Tooltips.
4. To migrate existing settings from upstream `Darkly`, copy `~/.config/darklyrc` to `~/.config/darkly-rimrc`.

> [!TIP]
> Pairing **No Borders** (or **No Side Borders**) with the subtle base outline gives the cleanest frosted-glass rim look.

---

## Syncing with Upstream Darkly

```bash
git remote add upstream https://github.com/Bali10050/Darkly.git
git fetch upstream
git merge upstream/main
cd arch && makepkg -Csfi
```

---

## Credits & License

- Upstream project: **[Bali10050/Darkly](https://github.com/Bali10050/Darkly)** (forked from Lightly / KDE Breeze).
- Hover-colored window outline concept inspired by **[Klassy](https://github.com/paulmcauley/klassy)**.
- Licensed under **GPL-2.0-or-later** (see [`COPYING`](COPYING)).
