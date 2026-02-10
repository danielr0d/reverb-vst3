# Echo VST3 Plugin

A simple stereo echo/delay VST3 plugin with the following features:

## Parameters
- **Mix**: Dry to wet blend (0-100%)
- **Echo Time**: Delay time from 0 to 2000ms
- **Feedback**: Feedback amount controlling repeats (0-100%)
- **Mode**: Wide (independent L/R delays) or Ping Pong (bouncing delays)

## Build Instructions

### Requirements
- CMake 3.15+
- C++17 compiler
- Git

### macOS / Linux
```bash
chmod +x build.sh
./build.sh
```

### Windows
```bash
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

## Output
The compiled VST3 plugin will be located in:
- macOS: `build/echovy3/Release/echovy3.vst3`
- Linux: `build/echovy3/echovy3.so`
- Windows: `build/echovy3/Release/echovy3.dll`

## Installation

### macOS
```bash
cp -r build/echovy3/Release/echovy3.vst3 ~/Library/Audio/Plug-Ins/VST3/
```

### Linux
```bash
mkdir -p ~/.vst3
cp build/echovy3/echovy3.so ~/.vst3/
```

### Windows
```
copy build\echovy3\Release\echovy3.dll "C:\Program Files\Common Files\VST3\"
```

## Plugin Info
- **Name**: Echo VST3
- **Type**: Audio Effect
- **Channels**: Stereo in / Stereo out
- **Max Delay**: 2 seconds
