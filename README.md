# Clinic Queue and Token Management System - Final Project Package

This package is arranged in the order requested by the course assignment:

1. `MidSem_Version/` contains the original mid-semester C++ project, retained separately.
2. `EndSem_Version/` contains the extended C++17 implementation, Qt 6 Widgets GUI source, tests, and CMake build setup.
3. `Documentation/` contains the combined LaTeX report and compiled PDF. The report presents the mid-semester version first and the end-semester extension second.

## Build the end-semester C++ backend on Windows

Open PowerShell in `EndSem_Version` and use a C++17 compiler plus CMake:

```powershell
cmake -S . -B build-backend -DCLINIC_BUILD_GUI=OFF
cmake --build build-backend --config Release
ctest --test-dir build-backend -C Release --output-on-failure
```

Run the console version:

```powershell
.\build-backend\Release\clinic_console.exe
```

With a single-configuration generator such as MinGW Makefiles, the executable may be in `build-backend\clinic_console.exe` instead.

## Build the Qt desktop GUI

The GUI uses Qt 6 Widgets. Install Qt 6 Widgets with a compiler kit matching the C++ compiler selected by CMake. For example, use the Qt MinGW kit with MinGW, or the Qt MSVC kit with the matching Visual Studio compiler.

Then configure CMake with the directory containing the selected Qt kit, adjusting the path for the installed Qt version and compiler kit:

```powershell
cmake -S . -B build-gui -DCLINIC_BUILD_GUI=ON -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
cmake --build build-gui --config Release
```

When Qt 6 Widgets is found, the build creates `clinic_gui.exe`. The GUI uses the same `clinic_core` library as the console application.

## Verification status

- Original mid-semester C++ source compiled separately with g++ in the available Linux environment.
- End-semester C++17 backend compiled with `-Wall -Wextra -Wpedantic -Wconversion -Wshadow`.
- CTest functional suite passed.
- AddressSanitizer and UndefinedBehaviorSanitizer test run passed with leak detection enabled.
- Console end-of-input smoke test exits cleanly.
- Combined LaTeX report compiled twice with pdfLaTeX and rendered for visual inspection.
- Qt 6 Widgets was not installed in the available build environment and external package access was unavailable. Therefore the Qt GUI source is included, but its compile and runtime launch must be verified after Qt is installed on the Windows machine.

## Screenshot checklist

Follow `Documentation/GUI_SCREENSHOT_CHECKLIST.md` to capture the nine end-semester GUI output states. The existing mid-semester screenshots are already included in the combined report. The end-semester GUI screenshot spaces are intentionally left as placeholders until genuine screenshots are supplied.

## Scope note

Priority is manually selected for demonstration and is not a medical triage mechanism. Patient records remain in memory during a run; report export creates a text snapshot and does not reload data at the next launch. This is an academic demonstration, not a production healthcare application.
