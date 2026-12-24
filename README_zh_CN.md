<h1 align="center">
  Cpp FluentUI 
</h1>

<p align="center">
  一个基于 Qt C++ 的 Fluent Design 风格组件库
</p>

<p align="center">
简体中文 | <a href="README.md">English</a>
</p>

<div align=center>
  <img src="docs/gallery-atomOneDark.png">
</div>

## 特性

+ **189 个 Fluent Design 控件**，基于 Qt C++ (C++17)
+ **3 套内置主题**：Light、Dark、Atom One Dark
+ **2300+ 图标**，基于 Segoe Fluent Icons 字体
+ 实时主题切换（信号槽机制）
+ 国际化支持（i18n）：中文（zh-CN）、英文（en-US）
+ 跨平台：Windows、Linux、macOS
+ Gallery 示例应用，附带代码示例
+ **Python 绑定**（PySide6）：181 个控件类 + 8 个工具类

## 环境要求

+ CMake >= 3.20
+ Qt 6.x（已测试 Qt 6.5.1、6.7.1、6.8.3、6.9.0）或 Qt 5.x
+ C++17 编译器
+ **Windows**：Visual Studio 2022
+ **Linux**：GCC
+ **macOS**：Clang

> 需要的 Qt 模块：Core、Widgets、Svg、Charts、Core5Compat

## 快速开始

### 使用 Visual Studio 2022 构建

1. 克隆仓库：

   ```shell
   git clone https://github.com/mowangshuying/FluentUI.git
   ```

2. 使用 Visual Studio 2022 打开 `FluentUI.sln`。

3. 编译解决方案。

4. 将 **Gallery** 设置为启动项目并运行。

### 使用 Qt Creator 构建

1. 克隆仓库：

   ```shell
   git clone https://github.com/mowangshuying/FluentUI.git
   ```

2. 使用 Qt Creator 打开 `CMakeLists.txt`。

3. 编译项目。

### 使用 CMake 命令行构建

1. 克隆仓库：

   ```shell
   git clone https://github.com/mowangshuying/FluentUI.git
   ```

2. 使用 Ninja 构建（推荐）：

   ```shell
   mkdir build && cd build
   cmake -DCMAKE_PREFIX_PATH=/path/to/Qt -GNinja ..
   cmake --build .
   ```

### 快速构建（Windows）

运行 `build&pack.bat` 一键完成配置、构建和打包（需要 Visual Studio 2022 和 Qt 6.9.0）。

   ```shell
   build&pack.bat
   ```

### CMake 选项

| 选项 | 默认值 | 说明 |
|------|--------|------|
| `USE_QRC` | `TRUE` | 使用 Qt 资源文件（qrc）构建 |
| `BUILD_GALLERY` | `TRUE` | 构建 Gallery 示例应用 |
| `BUILD_PYTHON_BINDINGS` | `FALSE` | 构建 PySide6 Python 绑定 |

## 第三方库

| 库 | 许可证 | 说明 |
|-----|--------|------|
| [framelesshelper](https://github.com/wangwenx190/framelesshelper) | MIT | 无边框窗口辅助库 |
| [qwindowkit](https://github.com/stdware/qwindowkit) | Apache 2.0 | 窗口工具包 |
| [Qt-Advanced-Docking-System](https://github.com/githubuser0xFFFF/Qt-Advanced-Docking-System) | LGPL v2.1 | 高级停靠系统 |
| [qscintilla](https://www.riverbankcomputing.com/software/qscintilla/) | GPL v3 | 代码编辑器组件 |
| [qrcode](https://github.com/nayuki/QR-Code-generator) | MIT | 二维码生成 |
| [cmark](https://github.com/commonmark/cmark) | BSD 2-Clause | CommonMark 解析器 |

> 所有第三方库以源代码形式集成在 `3rdparty/` 目录中；framelesshelper 与 qwindowkit 静态链接，无额外 DLL。

## Python 绑定

FluentUI 提供用 Shiboken6 生成的 PySide6 绑定层，打包为两个带类型信息的子包：`PySide6FluentUI.controls`（181 个控件类）与 `PySide6FluentUI.utils`（8 个工具类）。类型桩（`.pyi` + `py.typed`）由 C++ 头文件生成，编辑器可静态分析 API。

```bash
# 前置依赖：Python 3.13、Qt 6.9.0、Visual Studio 2022、LLVM 18
pip install PySide6==6.9.0 shiboken6==6.9.0 shiboken6-generator==6.9.0

cmake -DBUILD_PYTHON_BINDINGS=ON -DCMAKE_PREFIX_PATH=C:/Qt/6.9.0/msvc2022_64 \
      -G"Visual Studio 17 2022" -A x64 <repo> -B <repo>/build-bindings
cmake --build <repo>/build-bindings --config Release --target PySide6FluentUI
# → <repo>/build-bindings/bindings/PySide6/Release/PySide6FluentUI.pyd
```

```python
from PySide6FluentUI.controls import FluPushButton
from PySide6FluentUI.utils import FluThemeUtils

FluThemeUtils.setTheme(FluThemeUtils.Light)
button = FluPushButton()
button.setText("Hello FluentUI!")
```

导出清单由 `bindings/PySide6/sync_exports.py` 依据 `bindings/PySide6/CMakeLists.txt` 中的 `FLUENTUI_HEADERS` 列表生成 —— 改那个列表并重跑脚本，不要手改 `__init__.py`。

wheel 打包与排障见 [bindings/PySide6/README.md](bindings/PySide6/README.md)。

## 项目结构

```
FluentUI/
├── controls/       # 189 个 Fluent Design 控件（静态库）
├── utils/          # 主题/图标/配置工具类（静态库）
├── gallery/        # 完整演示应用（59 个页面）
├── examples/       # 77 个单控件演示（可执行文件）
├── bindings/PySide6/  # PySide6 Python 绑定（Shiboken6 生成）
├── 3rdparty/       # 6 个第三方库（源码集成）
├── stylesheet/     # 588 个 QSS 文件（每套主题 196 个 × 3 套）
├── i18n/           # 国际化（zh-CN, en-US）
├── code/           # Markdown 代码示例（68 个文件）
├── res/            # 图片、字体、Emoji SVG
├── scripts/        # 构建/打包/格式化脚本
├── docs/           # 文档和截图
└── config/         # 运行时配置
```

## 架构

```
Gallery / Examples
  └── FluentUI::Controls（静态库）
        ├── FluWidget          # 基类，提供主题感知
        ├── FluFrameLessWidget # 无边框窗口（framelesshelper）
        ├── FluWindowKitWidget # 窗口工具包集成
        └── FluentUI::Utils    # 主题/图标/配置管理
```

### 控件分类

| 分类 | 控件 |
|------|------|
| **按钮** | FluPushButton、FluToggleButton、FluSplitButton、FluDropDownButton、FluAppBarButton... |
| **输入** | FluLineEdit、FluSearchLineEdit、FluPasswordBox、FluSpinBox、FluAutoSuggestBox... |
| **选择** | FluCheckBox、FluRadioButton、FluToggleSwitch、FluComboBox、FluSegmented... |
| **导航** | FluVNavigationView、FluHNavigationView、FluMSNavigationView... |
| **对话框** | FluDialog、FluMessageBox、FluConfirmFlyout、FluTeachingTip、FluInfoBar... |
| **日期/时间** | FluCalendarView、FluCalendarDatePicker、FluDatePicker、FluTimePicker... |
| **布局** | FluExpander、FluPivot、FluStackedLayout、FluFlowLayout... |
| **代码编辑** | FluCodeBox、FluScintilla、FluTerminalWidget... |

## 文档

详细文档和代码示例请参见 [docs](./docs) 目录。

## 参考

+ [microsoft/WinUI-Gallery](https://github.com/microsoft/WinUI-Gallery) - WinUI 和 Fluent Design System 示例
+ [zhiyiYo/PyQt-Fluent-Widgets](https://github.com/zhiyiYo/PyQt-Fluent-Widgets) - PyQt Fluent Design 控件库
+ [Sepera-okeq/QtFluentWin11](https://github.com/Sepera-okeq/QtFluentWin11) - Windows 11 风格的 Qt Fluent Design
+ [zhuzichu520/FluentUI](https://github.com/zhuzichu520/FluentUI) - QML 版 FluentUI

## 许可证

本项目基于 [GNU 宽松通用公共许可证 v2.1](LICENSE.LGPL)。
