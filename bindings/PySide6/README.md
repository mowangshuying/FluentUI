# PySide6FluentUI

Python bindings for the FluentUI C++ library — Fluent Design widgets for PySide6, generated with Shiboken6.

The bindings come in two layers:

+ a native extension module, `PySide6FluentUI.pyd`, produced by Shiboken6 from `typesystems/fluentui_typesystem.xml`;
+ a Python package layer, `PySide6FluentUI/`, that re-exports the bound classes into typed subpackages and registers the DLL search paths on Windows.

## Prerequisites

| Dependency | Version | Notes |
|------------|---------|-------|
| Python | 3.13 | `requires-python >= 3.13` in `pyproject.toml` |
| Qt | 6.9.0 | needs the `qtcharts` and `qt5compat` modules |
| Visual Studio 2022 | MSVC v143 | |
| CMake | >= 3.20 | |
| PySide6 / shiboken6 | 6.9.0 | `pip install PySide6==6.9.0 shiboken6==6.9.0` |
| shiboken6-generator | 6.9.0 | generator only, not shipped at runtime |
| LLVM | 18 | Shiboken parses C++ headers with Clang; set `LLVM_INSTALL_DIR` |

The `.pyd` is ABI-locked to the PySide6/Qt pair it was built against. Build it against 6.9.0 and run it on 6.9.0.

## Build from Source

```bash
pip install PySide6==6.9.0 shiboken6==6.9.0 shiboken6-generator==6.9.0

cmake -DBUILD_PYTHON_BINDINGS=ON -DBUILD_GALLERY=OFF \
      -DCMAKE_PREFIX_PATH=C:/Qt/6.9.0/msvc2022_64 \
      -G"Visual Studio 17 2022" -A x64 -S <repo> -B <repo>/build-bindings

cmake --build <repo>/build-bindings --config Release --target PySide6FluentUI
# → <repo>/build-bindings/bindings/PySide6/Release/PySide6FluentUI.pyd
```

Drop that `.pyd` next to `PySide6FluentUI/__init__.py` and the package is importable.

## Build a Wheel

```bash
cd bindings/PySide6
build_wheel.bat [Qt_PATH]        # Qt_PATH defaults to C:/Qt/6.9.0/msvc2022_64
# → dist/PySide6FluentUI-1.0.0-*.whl
```

The script configures CMake, builds the extension, copies the `.pyd` plus the DLLs that PySide6's pip package does not ship (`Qt6Core5Compat.dll`), regenerates the stubs, and runs `python -m build --wheel`. Qt Advanced Docking is linked statically, so no docking DLL is needed.

## Package Layout

```
PySide6FluentUI/
├── __init__.py            # registers DLL directories, re-exports the native module
├── PySide6FluentUI.pyd    # the Shiboken6 extension
├── PySide6FluentUI.pyi    # type stubs
├── py.typed               # PEP 561 marker — Pylance honours the stubs
├── Qt6Core5Compat.dll     # not shipped by the PySide6 wheel
├── controls/__init__.py   # 181 control classes
├── utils/__init__.py      # 8 utility classes
└── examples/              # in-package examples
```

Prefer the subpackages over the flat namespace:

```python
from PySide6FluentUI.controls import FluPushButton
from PySide6FluentUI.utils import FluThemeUtils

FluThemeUtils.setTheme(FluThemeUtils.Light)
```

The two `__init__.py` files are **generated** by `sync_exports.py` from the `FLUENTUI_HEADERS` list in `CMakeLists.txt`. Add a control to that list, rerun the script, and the exports follow. Hand-editing them is not supported: explicit imports are what keep the exports statically analyzable, which `import *` plus a computed `__all__` is not.

## What Is Bound

181 control classes in `PySide6FluentUI.controls`, 8 helpers in `PySide6FluentUI.utils`:

`FluThemeUtils`, `FluConfigUtils`, `FluStyleSheetUtils`, `FluIconUtils`, `FluTranslatorUtils`, `FluLogUtils`, `FluEmoijUtils`, `FluObjectPtrUtils`

The controls cover buttons, input, selection, navigation, dialogs and flyouts, date/time pickers, containers, display widgets, tables/lists/trees, scroll bars, system tray and window shells. The authoritative list is `PySide6FluentUI.controls.__all__` — it is generated, so read it from the package rather than from this file.

```bash
python -c "import PySide6FluentUI.controls as c; print(len(c.__all__))"
```

## Type Stubs

`generate_stubs.py` builds `PySide6FluentUI.pyi` with a hybrid strategy: runtime introspection of the built extension decides the structure (which classes and members exist, and whether a member is an instance, class or static method), while `header_signatures.py` reads the C++ headers to supply the types — `inspect.signature` on a Shiboken method almost never recovers a C++ return or argument type.

```bash
python generate_stubs.py <build_dir> <qt_path> <pkg_dir>
```

## Examples

`bindings/PySide6/examples/` holds runnable demos:

| Script | Covers |
|--------|--------|
| `demo_all_controls.py` | every bound widget |
| `demo_input.py` | LineEdit, ComboBox, SpinBox, … |
| `demo_navigation.py` | TabBar, Pivot, VNavigationView, … |
| `demo_dialogs.py` | dialogs and flyouts |
| `demo_theme.py` | theme switching |

```bash
python bindings/PySide6/examples/demo_all_controls.py
```

## Tests

```bash
python bindings/PySide6/test_bindings.py
```

The test covers the package layer, not just the bare extension: the package `__init__`, `PySide6FluentUI.controls` and `PySide6FluentUI.utils`. Path resolution is env-driven, no hardcoded machine paths:

| Variable | Effect |
|----------|--------|
| `FLUENTUI_BINDINGS_BUILD_DIR` | build dir, defaults to `<repo>/build-bindings` |
| `FLUENTUI_QT_DIR` | Qt dir, defaults to `C:\Qt\6.9.0\msvc2022_64` |
| `FLUENTUI_BINDINGS_SMOKE=1` | additionally instantiate a widget offscreen |

## Troubleshooting

**`ImportError: DLL load failed`** — the `.pyd` needs Qt and PySide6 DLLs. `__init__.py` registers the package dir, the PySide6 dir and the shiboken6 dir via `os.add_dll_directory`. If it still fails, add the Qt bin dir yourself:

```python
import os
os.add_dll_directory(r"C:\Qt\6.9.0\msvc2022_64\bin")
```

**Shiboken generation fails** — the generator lives in a separate package: `pip install shiboken6-generator==6.9.0`, and `LLVM_INSTALL_DIR` must point at an LLVM 18 install.

**Crashes on import** — version mismatch. The `.pyd` is pinned to the PySide6/Qt it was built against; install exactly `PySide6==6.9.0 shiboken6==6.9.0`.

## License

LGPL-2.1 — see [LICENSE](../../LICENSE.LGPL).

## Links

- [FluentUI C++ repository](https://github.com/mowangshuying/FluentUI)
- [PySide6](https://doc.qt.io/qtforpython/) · [Shiboken](https://doc.qt.io/qtforpython/shiboken/)
