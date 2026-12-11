# coreterminal-custom

A modified version of [CoreTerminal](https://gitlab.com/cubocore/coreapps/coreterminal) from the CuboCore project: a simple Qt6 terminal emulator based on qtermwidget6.

This is a personal fork, not an official CuboCore release. It is based on CoreTerminal v5.0.0 and was tested on FreeBSD.

## Changes compared to upstream

- Dark toolbar with white icons (via the `dark.qss` stylesheet)
- Copy / Paste buttons on the toolbar instead of the serial terminal button
- Default font size set to 9

## Build instructions

### Requirements

- C++ compiler (clang or gcc)
- CMake
- Qt6 (base and widgets)
- qtermwidget6
- the CuboCore libraries required by upstream CoreTerminal (see `find_package` lines in `CMakeLists.txt`)

On FreeBSD the dependencies are installed with pkg (exact package names may differ, check with `pkg search`):

```
doas pkg install cmake qt6-base qtermwidget6
```

### Build

```
git clone https://github.com/pahanchik68/coreterminal-custom.git
cd coreterminal-custom
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Run

```
QT_QPA_PLATFORMTHEME=qt6ct ./build/coreterminal -stylesheet dark.qss
```

`qt6ct` is optional and only affects the overall Qt theme. The `-stylesheet dark.qss` option applies the dark toolbar.

## License

CoreTerminal is licensed under the GNU General Public License v3.0. This fork keeps the same license, see the `LICENSE` file.

Original project: https://gitlab.com/cubocore/coreapps/coreterminal
