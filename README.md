# Jacket Armor Layer (JOA)

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-555)
![Dependencies](https://img.shields.io/badge/dependencies-none-success)
![License](https://img.shields.io/badge/license-MIT-green)

A small quality-of-life mod for GTA VI that keeps your jacket visible when wearing body armor. It tracks Jason and Lucia independently, including when both protagonists are together.

> [!IMPORTANT]
> **JOA and [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore) are not compatible with each other.** Choose one mod only. Remove the other mod's DLL from your `mods` folder before starting the game.

## Features

- Keeps eligible jackets equipped alongside body armor.
- Independent jacket tracking for Jason and Lucia.
- Handles character switching and supported accessory changes.
- Compact logs and a single, standalone DLL.

## Installation

1. Close the game and its loader.
2. Download `JacketArmorLayer.dll` from the [latest release](https://github.com/kAly-59/jacket-armor-layer/releases/latest).
3. Remove any older JacketArmorLayer DLL and **Auto Jacket Restore (AJR)** from the loader's `mods` directory. The two mods are alternatives; do not install both.
4. Place the new DLL in `mods` and launch the game normally.

Start with jackets on and body armor off so the mod can learn the current outfits. For dual-character play, bring both protagonists together and wait five seconds before equipping armor. To uninstall, close the game and remove the DLL.

## Compatibility and limitations

- Windows x64; the game and a compatible loader are required.
- The beta.1 implementation was tested in-game by the author and promoted to stable v1.0.0 without changing its behavior.
- Other game builds, loaders and outfits are not guaranteed compatible. A jacket already missing at startup cannot be inferred. Unsupported outfits may remain unchanged.
- JOA tracks equipment state; its log is not proof of rendered geometry or absence of clipping.

If you encounter an issue, please [open an issue](https://github.com/kAly-59/jacket-armor-layer/issues) with your loader/version, character, outfit, reproduction steps and relevant `JacketArmorLayer.log` entries. Review your log before sharing it.

## Development

- [Build instructions](docs/BUILD.md)
- [Validation and known limits](docs/VALIDATION.md)
- [Release notes](docs/RELEASE.md)
- [Changelog](CHANGELOG.md)

- Build with GNU make, GCC, GNU binutils with i386pep support and Python 3 on Linux x86-64.
- Run `make test` and `sha256sum -c SHA256SUMS`.
- The release DLL is generated in `dist/`. The instrumented `.build/trace.dll` is for simulation only.
- Validation includes 87 simulated scenarios and accessory tests; these tests do not guarantee compatibility with every game build.
- Optional replay scripts require original session logs, excluded for privacy.

See [CHANGELOG.md](CHANGELOG.md) for version history and [LICENSE](LICENSE) for the MIT license.
