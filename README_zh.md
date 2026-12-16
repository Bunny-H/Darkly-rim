# Darkly-rim

[English](README.md) | 简体中文

> **[Bali10050/Darkly](https://github.com/Bali10050/Darkly) 的个人衍生版** —— 完整保留 Darkly 原生的 Qt6 控件风格、毛玻璃标题栏与丝滑动画，同时参考 [Klassy](https://github.com/paulmcauley/klassy) 加入了可自定义的**窗口精细轮廓 + 标题栏按钮悬停边框变色**效果。
>
> 如需原版 Darkly、Flatpak 打包或官方预编译包，请前往上游仓库 **[Bali10050/Darkly](https://github.com/Bali10050/Darkly)**。

---

## Darkly-rim 新增特性

- **常态极细窗口轮廓**：基于 KWin 原生 GPU 加速的 `KDecoration3::BorderOutline` 绘制，即使窗口设为「无边框」也能完美贴合圆角，并自动适配窗口聚焦状态与屏幕贴边/平铺。
- **标题栏按钮悬停联动变色**：鼠标移到关闭、最大化、最小化按钮上时，窗口外圈轮廓会同步 Darkly 按钮自身的 `InOutQuad` 缓动曲线与动画时长，平滑过渡颜色与粗细；在按钮之间直接滑动时也会无缝过渡，不闪烁不回弹。
  | 按钮 | 默认悬停边框颜色 |
  | :--- | :--- |
  | **关闭 (`×`)** | 珊瑚红 `#f2555a` |
  | **最大化 / 还原 (`□`)** | 暖黄 `#f5c542` |
  | **最小化 (`−`)** | 天蓝 `#4ea8ff` |
- **独立的「轮廓」设置标签页**：在 **系统设置 → 颜色和主题 → 窗口装饰 → Darkly 配置 → 轮廓** 中可自由调整：
  - 开关基础窗口轮廓，调节不透明度与粗细（`px`）
  - 开关悬停按钮边框变色，调节悬停时的不透明度与粗细（`px`）
  - 分别自定义关闭、最大化、最小化按钮对应的边框颜色
- **多语言界面**：支持英文（默认）、简体中文（`zh_CN`）、繁体中文（`zh_TW`）、日语（`ja`）、韩语（`ko`）、德语（`de`）、法语（`fr`）。

---

## 环境要求

- KDE Plasma 6，且 **KDecoration3 >= 6.6.0**（用于 `KDecoration3::BorderOutline` 轮廓接口；更低版本仍可编译，但「轮廓」设置页会自动禁用）。
- Qt6 / KDE Frameworks 6 编译依赖（与原版 Darkly 一致）。

---

## 安装方式

### Arch Linux / CachyOS 等 Arch 系发行版（推荐）

仓库内置了 [`arch/PKGBUILD`](arch/PKGBUILD)，包名为 `darkly-rim-git`（已声明 `provides=('darkly')`、`conflicts=('darkly')`），可干净替换原版且不会被常规 `pacman`/`paru` 更新覆盖：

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

1. 打开 **系统设置 → 颜色和主题 → 窗口装饰**，选择 **Darkly**。
2. 点击 Darkly 右下角的配置图标，切到 **轮廓** 标签页，按喜好调节颜色、不透明度与线宽。
3. 如果你之前已经安装并加载过原版 `darkly`，替换安装后若未立即看到新效果，**注销并重新登录**让 KWin 加载新版窗口装饰插件即可。

> [!TIP]
> 在窗口装饰页面把「窗口边框大小」设为 **无边框** 或 **无侧边框**，再配合本分支的极细轮廓线，毛玻璃边缘的观感最精致。

---

## 同步上游 Darkly 更新

```bash
git remote add upstream https://github.com/Bali10050/Darkly.git
git fetch upstream
git merge upstream/main
cd arch && makepkg -si
```

---

## 致谢与协议

- 上游项目：**[Bali10050/Darkly](https://github.com/Bali10050/Darkly)**（基于 Lightly 与 KDE Breeze）。
- 悬停按钮联动窗口边框变色的灵感来自 **[Klassy](https://github.com/paulmcauley/klassy)**。
- 遵循 **GPL-2.0-or-later** 开源协议（详见 [`COPYING`](COPYING)）。
