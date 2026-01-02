# Simple 303 - A JUCE-Based TB-303 Synthesizer Emulation

A minimalist monophonic synthesizer plugin that emulates the classic Roland TB-303 bassline synthesizer.

## Features

- **Classic 303 Sound**: Sawtooth and square/pulse wave oscillator
- **Resonant Low-Pass Filter**: 24dB/octave ladder filter with resonance control
- **Envelope Generators**: Dedicated filter and amplitude envelopes
- **Portamento/Slide**: Smooth pitch transitions between notes
- **Full Automation**: All parameters are automatable in your DAW
- **Multi-Format Support**: VST3, AU, and Standalone

## MIDI Control

Simple303 follows industry-standard MIDI CC mappings for maximum compatibility:

### Velocity-Sensitive Accent
- Play notes with **varying velocity** for dynamic, expressive basslines
- Higher velocity = brighter filter cutoff + louder volume
- No CC needed—just play naturally on your MIDI controller

### Legato Slide Detection (Automatic)
- **Hold one note, then play the next before releasing** → automatic smooth glide
- Creates classic 303 portamento effect without needing to toggle anything
- Works seamlessly in any MIDI sequencer or DAW

### Industry-Standard MIDI CC Mappings

| CC | Name | Range | Purpose |
|----|----|-------|---------|
| **5** | Portamento Time | 0-127 → 0-500ms | Control slide/portamento duration |
| **65** | Portamento On/Off | 0-63 (Off) / 64-127 (On) | Manual slide toggle |
| **71** | Resonance | 0-127 → 0.0-1.0 | Filter resonance control |
| **72** | Release Time | 0-127 → 1-1000ms | Envelope release time |
| **73** | Attack Time | 0-127 → 1-100ms | Envelope attack time |
| **74** | Brightness/Cutoff | 0-127 → 100Hz-15kHz | Filter cutoff frequency |

### Usage Examples

1. **Dynamic Accent (Velocity)**
   - Play hard notes for punchy, bright basses
   - Play soft notes for subtle, filtered tones
   - Perfect for expressive performance

2. **Legato Slide (Automatic)**
   ```
   [Hold C] → [Play E before releasing C] → smooth glide from C to E
   ```

3. **Manual Slide Control**
   - Send CC 65 = 127 to enable slide
   - Send CC 65 = 0 to disable
   - Then play notes for always-on portamento

4. **Filter Sweeps (Automation)**
   - Record/automate CC 74 in your DAW
   - Creates classic acid house filter sweeps
   - Combine with high resonance (CC 71) for character

5. **Live Performance**
   - Map CC 5 to a fader/knob on your MIDI controller
   - Adjust slide time in real-time between notes
   - Adds expressive control to your playing

## Parameters

- **Waveform**: Select between Sawtooth and Square/Pulse waves
- **Pulse Width**: Adjust pulse width when in square/pulse mode
- **Filter Cutoff**: Control the main filter frequency (100Hz - 15kHz)
- **Resonance**: Add resonance to the filter for that characteristic "squelchy" 303 sound
- **Attack**: Filter and amplitude envelope attack time (1-100ms)
- **Release**: Filter and amplitude envelope release time (1-1000ms)
- **Filter Envelope Amount**: Control how much the envelope modulates the filter
- **Slide Time**: Portamento time for smooth pitch transitions (0-500ms)

## Building

### Prerequisites

- CMake 3.24 or higher
- A C++20 compatible compiler
- JUCE framework (will be cloned via CMake)

### Build Instructions

#### On Windows (Visual Studio)

```bash
cmake -B build
cmake --build build --config Release
```

#### On macOS (Xcode)

```bash
cmake -B build -G Xcode
cmake --build build --config Release
```

#### On Linux

```bash
cmake -B build
cmake --build build --config Release
```

The compiled plugin will be in the `build/Simple303_artefacts` directory.

## Installation

### VST3
Copy the `Simple303.vst3` file to your DAW's VST3 plugin folder:
- **Windows**: `C:\Program Files\Common Files\VST3\`
- **macOS**: `~/Library/Audio/Plug-Ins/VST3/`
- **Linux**: `~/.vst3/`

### AU (macOS only)
Copy the `Simple303.component` to:
- `~/Library/Audio/Plug-Ins/Components/`

### Standalone
Run the `Simple303` executable directly.

## Usage

1. Load Simple 303 in your DAW
2. Play notes with your MIDI controller or keyboard
3. Adjust the parameters to shape your sound
4. Use **Slide** for smooth bassline transitions
5. Increase **Resonance** and adjust **Filter Cutoff** for classic acid sounds

## Tips for Classic 303 Sounds

- Use **Sawtooth** wave with high **Resonance** for bright, cutting sounds
- Set **Filter Envelope Amount** high and use short **Attack** for punchy basses
- Enable **Slide** with moderate time for smooth, connected basslines
- Sweep the **Filter Cutoff** parameter for classic acid effect

## Architecture

- **Voice.cpp/h**: Main synthesizer voice combining oscillator, filter, and envelopes
- **Oscillator.cpp/h**: Simple waveform generator
- **Filter.cpp/h**: Moog-style ladder filter implementation
- **Envelope.cpp/h**: Attack/Release envelope generator
- **PluginProcessor.cpp/h**: Main audio processor and parameter management
- **PluginEditor.cpp/h**: User interface

## Notes

This is a **monophonic** synthesizer - it can only play one note at a time, just like the original TB-303. Notes received while one is already playing will retrigger the existing voice.

## License

Created as an educational audio plugin example using JUCE.

## Resources

- [JUCE Framework](https://juce.com)
- [TB-303 Synthesis Guide](https://en.wikipedia.org/wiki/Roland_TR-808)
- [PampelJUCE Template](https://melatonin.dev/manuals/pamplejuce)
