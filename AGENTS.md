# Repository Guidelines

## Project Structure & Module Organization
- `CMakeLists.txt` defines the JUCE plugin target; `CMakePresets.json` helps generator selection.
- `src/PluginProcessor.*` handles parameters and DSP wiring; `src/PluginEditor.*` renders the rotary UI.
- `src/Synth/` hosts oscillator, filter, envelope, and voice modules.
- `JUCE/` should be present at the repo root; `build/` and `cmake-build-debug/` are generated outputs.

## Build, Test, and Development Commands
- Configure and build (Release): `cmake -B build` then `cmake --build build --config Release`.
- Debug build: `cmake --build build --config Debug` after configuration.
- Clean rebuild: remove `build/` then re-run configuration. Artefacts land in `build/Simple303_artefacts/<config>/`.

## Coding Style & Naming Conventions
- C++20, 4-space indentation, and explicit `juce::` prefixes; keep includes minimal and ordered.
- Use PascalCase for classes, camelCase for members/parameters (e.g., `slideTimeParam`), and stable parameter IDs as defined in headers.
- Mirror existing brace and spacing layout; avoid introducing new dependencies without discussion.

## Testing Guidelines
- No automated tests yet; validate by building the VST3/Standalone and loading in a DAW/host.
- Smoke checklist: parameter automation works, slide toggle/CC mappings respond, and the UI resizes without layout glitches.
- For DSP changes, audition with a short MIDI clip covering accents and slides before opening a PR.

## Commit & Pull Request Guidelines
- Follow existing concise, imperative titles with optional context prefix (e.g., `Refactor: simplify Voice init`).
- Keep one logical change per commit; add a short body if behavior changes.
- PRs should state motivation and user impact, list manual test notes, and attach screenshots/GIFs for UI tweaks.
- Link related issues when available and ensure the CMake build passes before requesting review.

## Configuration Tips
- Expect the `JUCE/` folder at the repo root; if using a shared JUCE install, adjust `add_subdirectory` in `CMakeLists.txt` or set `JUCE_DIR` before configuring CMake.
- Keep large assets or presets out of version control unless required for examples.
