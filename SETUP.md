# Setup Instructions for Simple 303

## Prerequisites

- CMake 3.24 or higher
- Git
- A C++20 compatible compiler:
  - **Windows**: Visual Studio 2019 or later
  - **macOS**: Xcode 12 or later
  - **Linux**: GCC 10+ or Clang 12+

## Step 1: Clone JUCE

Clone the JUCE framework into the project directory:

```bash
cd C:\code\simple303
git clone https://github.com/juce-framework/JUCE.git
```

Or, if you prefer a specific version:

```bash
git clone --branch develop https://github.com/juce-framework/JUCE.git
```

This creates a `JUCE` subdirectory that the CMakeLists.txt will reference.

## Step 2: Configure the Build

### Windows (Visual Studio)

```bash
cd C:\code\simple303
cmake -B build -G "Visual Studio 17 2022" -A x64
```

For Visual Studio 2019, use `"Visual Studio 16 2019"` instead.

### macOS (Xcode)

```bash
cd /path/to/simple303
cmake -B build -G Xcode
```

### Linux (Unix Makefiles)

```bash
cd /path/to/simple303
cmake -B build
```

## Step 3: Build the Project

### Windows

```bash
cmake --build build --config Release
```

### macOS and Linux

```bash
cmake --build build --config Release
```

Or use `Debug` for debug builds.

## Step 4: Locate the Built Plugin

After building, the plugin will be in:

```
build/Simple303_artefacts/Release/
```

You'll find:
- `Simple303.vst3` (VST3 plugin)
- `Simple303.au` (AU plugin, macOS only)
- `Simple303` (Standalone executable)

## Troubleshooting

### "Could not find JUCE"

Make sure the JUCE directory exists at `C:\code\simple303\JUCE`. If it doesn't:

```bash
git clone https://github.com/juce-framework/JUCE.git JUCE
```

### CMake Cache Issues

If you're having issues, clear the build directory and reconfigure:

```bash
rm -rf build
cmake -B build
```

### Compilation Errors

Ensure you have a recent C++ compiler installed:
- **Windows**: Install Visual Studio Build Tools or Visual Studio Community
- **macOS**: Run `xcode-select --install`
- **Linux**: Install build-essential: `sudo apt install build-essential cmake git`

## Optional: Using an Existing JUCE Installation

If you already have JUCE installed elsewhere, you can modify the CMakeLists.txt:

Change this line:
```cmake
add_subdirectory(JUCE)
```

To:
```cmake
add_subdirectory(/path/to/your/JUCE)
```

Or set the `JUCE_DIR` environment variable:

```bash
export JUCE_DIR=/path/to/JUCE
cmake -B build
```

## Next Steps

Once built, follow the installation instructions in README.md to install the plugin in your DAW.
