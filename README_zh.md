# Darkly-rim

[English](README.md) | 简体中文

> **[Bali10050/Darkly](https://github.com/Bali10050/Darkly) 的个人衍生版** —— 采用完全独立的 **`Darkly-rim`** 命名空间，可与原版 Darkly 干净并存；在完整保留 Darkly 原生 Qt6 控件风格、标题栏与丝滑动画的基础上，加入了可自定义的**窗口精细轮廓 + 标题栏按钮悬停边框变色**（灵感来自 [Klassy](https://github.com/paulmcauley/klassy)），以及**开始菜单 / 状态与通知 / 面板透明与自适应高斯模糊**效果。
>
> 如需原版 Darkly、Flatpak 打包或官方预编译包，请前往上游仓库 **[Bali10050/Darkly](https://github.com/Bali10050/Darkly)**。

---

## Darkly-rim 新增特性

- **与原版 `Darkly` 干净并存**：所有插件（含 Qt6 控件样式、原生 QQC2 样式 `org.kde.darklyrim`、Kirigami 平台插件 `org.kde.darklyrim.so`、KWin 特效 `darklyRimFloatingTitlebar.so`）、配置模块、Plasma 主题、配色方案、配置文件（`~/.config/darkly-rimrc`）、D-Bus 通道与启动器（`darkly-rim-settings6`）全部独立为 `Darkly-rim` / `darkly-rim` / `darklyrim`，无需卸载原版 `Darkly`，可在系统设置中同时保留并自由切换。
- **原生 Qt Quick Controls 2（QQC2）与 Kirigami 样式（`org.kde.darklyrim`）**：同步上游 v0.7.0 的原生 QQC2 引擎，当应用程序风格选为 **Darkly-rim** 时自动接管 `org.kde.desktop`，让系统设置、Discover、NeoChat、Haruna 等 QML/Kirigami 应用原生渲染 Darkly 控件与半透明弹出菜单模糊、同步显示器刷新率驱动 `QQuickWidget` 动画，并实时响应 `~/.config/darkly-rimrc` 配置变更。
- **Plasma 透明与自适应高斯模糊**：在 **系统设置 → 颜色和主题 → 应用程序风格 → Darkly-rim 配置 → Plasma**（或直接运行 `darkly-rim-settings6`）中可自由配置：
  - 一键启用 **开始菜单、状态与通知（所有 Plasma 弹窗）**，以及可选的 **任务栏面板** 与 **悬浮提示框** 的透明与高斯模糊效果
  - **双态自适应不透明度切换**：支持无窗口最大化时使用较通透的高斯模糊，有窗口最大化时自动切换为另一套不透明度（保留背景高斯模糊，或按需拉到 100% 不透明）
  - 可自由调节常态/最大化态不透明度、背景对比度增强，以及可选的 KWin 全局模糊强度（1–15）快捷滑块
  - **严格主题隔离**：所有覆写仅写入 `~/.local/share/plasma/desktoptheme/darkly-rim/`，切换到 Breeze、原版 `Darkly` 或其他任何 Plasma 主题时零污染
- **Plasma 通知栏与弹窗顶/底栏视觉增强（`plasmoidheading.svg`）**：补全原生 `PlasmoidHeading` 主题素材，为通知弹窗与系统托盘提供柔和玻璃渐变顶栏及 **2px 凹槽进度底轨**（正好承接通知的蓝色倒计时条，无进度条或倒计时快结束时也不再空旷），并配套带 1px 细分割线的镜像底栏以统一开始菜单、状态与通知等弹窗观感。
- **常态极细窗口轮廓**：基于 KWin 原生 GPU 加速的 `KDecoration3::BorderOutline` 绘制，即使窗口设为「无边框」也能完美贴合圆角，并自动适配窗口聚焦状态与屏幕贴边/平铺。
- **标题栏按钮悬停联动变色**：鼠标移到关闭、最大化、最小化按钮上时，窗口外圈轮廓会同步 Darkly 按钮自身的 `InOutQuad` 缓动曲线与动画时长，平滑过渡颜色与粗细；在按钮之间直接滑动时也会无缝过渡，不闪烁不回弹。
  | 按钮 | 默认悬停边框颜色 |
  | :--- | :--- |
  | **关闭 (`×`)** | 珊瑚红 `#f2555a` |
  | **最大化 / 还原 (`□`)** | 暖黄 `#f5c542` |
  | **最小化 (`−`)** | 天蓝 `#4ea8ff` |
- **独立的「轮廓」设置标签页**：在 **系统设置 → 颜色和主题 → 窗口装饰 → Darkly-rim 配置 → 轮廓** 中可自由调整：
  - 开关基础窗口轮廓，调节不透明度与粗细（`px`）
  - 开关悬停按钮边框变色，调节悬停时的不透明度与粗细（`px`）
  - 分别自定义关闭、最大化、最小化按钮对应的边框颜色
- **多语言界面**：支持英文（默认）、简体中文（`zh_CN`）、繁体中文（`zh_TW`）、日语（`ja`）、韩语（`ko`）、德语（`de`）、法语（`fr`）。

---

## 环境要求

- KDE Plasma 6，且 **KDecoration3 >= 6.6.0**（用于 `KDecoration3::BorderOutline` 轮廓接口；更低版本仍可编译，但「轮廓」设置页会自动禁用）。
- **KWin >= 6.7**（可选，用于编译悬浮标题栏 KWin 特效；旧版 KWin 可传入 `-DWITH_KWIN_EFFECT=OFF` 关闭）。
- **Qt >= 6.8** 与 **KDE Frameworks >= 6.14**（用于编译原生 Qt Quick Controls 2 样式；旧版环境可传入 `-DWITH_QQC2_STYLE=OFF` 关闭）。
- Qt6 / KDE Frameworks 6 编译依赖（与原版 Darkly 一致）。

---

## 安装方式

### 预编译安装包（GitHub Releases）

可在 **[Releases](https://github.com/Bunny-H/Darkly-rim/releases)** 页面直接下载由 GitHub Actions 在各发行版原生容器中构建的 Qt6 安装包，涵盖 **Arch Linux**（`.pkg.tar.zst`）、**Fedora**（`.rpm`）、**openSUSE Tumbleweed**（`.rpm`）、**Debian**（`.deb`）与 **Ubuntu / Kubuntu**（`.deb`）。

### Arch Linux / CachyOS 等 Arch 系发行版（源码构建）

仓库内置了 [`arch/PKGBUILD`](arch/PKGBUILD)，包名为 `darkly-rim-git`，已解除与原版 `darkly` 的包冲突，可与原版并存安装：

```bash
git clone https://github.com/Bunny-H/Darkly-rim.git
cd Darkly-rim/arch
makepkg -si
```

### 其他发行版（手动编译 Qt6）

先按 [原版 Darkly 文档](https://github.com/Bali10050/Darkly#manual) 安装对应发行版的 Qt6 / KF6 构建依赖，然后运行：

```bash
git clone https://github.com/Bunny-H/Darkly-rim.git
cd Darkly-rim
./install.sh QT6
```

或使用 CMake 手动编译安装：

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

### 启用与配置

1. 打开 **系统设置 → 颜色和主题**，在「应用程序风格」「窗口装饰」「Plasma 视觉风格」（及可选「颜色」）中分别选择 **Darkly-rim**。
2. 点击 **Darkly-rim** 窗口装饰的配置图标（或运行 `darkly-rim-settings6`），切到 **轮廓** 标签页调节边框颜色、不透明度与线宽。
3. 在 **Darkly-rim** 控件风格配置的 **Plasma** 标签页中，开启透明与高斯模糊效果，并按需配置常态与最大化态的不透明度及 KWin 背景模糊强度。
4. 如需保留之前在原版 `Darkly` 中调好的参数，可将 `~/.config/darklyrc` 复制为 `~/.config/darkly-rimrc`。

> [!TIP]
> 在窗口装饰页面把「窗口边框大小」设为 **无边框** 或 **无侧边框**，再配合本分支的极细轮廓线，毛玻璃边缘的观感最精致。

---

## 同步上游 Darkly 更新

```bash
git remote add upstream https://github.com/Bali10050/Darkly.git
git fetch upstream
git merge upstream/main
cd arch && makepkg -Csfi
```

---

## 致谢与协议

- 上游项目：**[Bali10050/Darkly](https://github.com/Bali10050/Darkly)**（基于 Lightly 与 KDE Breeze）。
- 悬停按钮联动窗口边框变色的灵感来自 **[Klassy](https://github.com/paulmcauley/klassy)**。
- 遵循 **GPL-2.0-or-later** 开源协议（详见 [`COPYING`](COPYING)）。
