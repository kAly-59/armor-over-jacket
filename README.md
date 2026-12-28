# Jacket Over Armor (JOA)

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-555)
![Dependencies](https://img.shields.io/badge/VISE-not%20required-success)
![Tests](https://img.shields.io/badge/mock%20tests-87%2F87-success)

A small quality-of-life mod for GTA VI that keeps your jacket equipped when you put on body armor, allowing both pieces to remain visible together. Works for both Jason and Lucia, including your companion when you are together.

> [!IMPORTANT]
> **JOA and [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore) are not compatible with each other.** Choose one mod only. Remove the other mod's DLL from your `mods` folder before starting the game.

## See it in action

<img src="screenshots/jason-jacket-and-armor.webp" alt="Jason wearing a jacket and body armor at the same time" width="397" height="359" />

*Gameplay demonstration I captured with Jason during alpha.21 development: the jacket remains visible with body armor.*

<details>
<summary>View the full-size gameplay screenshot</summary>

![Full-size JOA gameplay screenshot](screenshots/jason-jacket-and-armor.webp)

</details>

## Features

- Keeps eligible jackets equipped alongside body armor.
- Independent jacket tracking for Jason and Lucia, including your companion when both protagonists are together.
- Supports character switching and repeated armor equip and remove cycles.
- Handles supported glasses and headwear changes without deliberately replacing those accessories.
- Compact logs that report equipment changes.
- Single DLL installation.

## Compatibility

| Target | Status |
| --- | --- |
| VODKA Continued | Exact tested version not recorded |
| Darner v2026.12.25.01 | Not yet separately verified |
| LARP More Better (LMB) v0.9.0 | Not yet separately verified |
| Other game builds or loaders | Not yet verified |

The beta.1 implementation was tested in-game by the author. Using a different loader or game build? If JOA works for you or you would like support for a specific version, please let me know by [opening an issue](https://github.com/kAly-59/jacket-armor-layer/issues).

### Tested hardware

- CPU: AMD Ryzen 5 5600
- GPU: NVIDIA GeForce RTX 5070 (12 GB VRAM)
- OS: Windows 11

This is my test setup, not a minimum requirement. Compatibility reports for other hardware are welcome.

## Installation

1. Close the game and its loader.
2. Download [`JacketArmorLayer.dll`](https://github.com/kAly-59/jacket-armor-layer/releases/latest/download/JacketArmorLayer.dll) from the [latest release](https://github.com/kAly-59/jacket-armor-layer/releases/latest).
3. Remove any older JOA DLL and Auto Jacket Restore (AJR) from the loader's `mods` directory and place the new DLL there.
4. Start the game normally.

Begin with your jacket on and armor off. For dual-character play, bring both protagonists together and wait five seconds before equipping armor. JOA will attempt to keep the recognized jacket equipped when the armor is worn.

To uninstall, close the game and delete the DLL from `mods`. A full restart is required when replacing or removing the mod.

## Behavior and limitations

JOA tracks an eligible jacket separately for each protagonist. A jacket already missing at startup cannot be inferred. Unsupported or ambiguous outfits may remain unchanged; clipping or unexpected visual behavior is possible. The log describes equipment state rather than rendered geometry.

A log named `JacketArmorLayer.log` is written by the mod. If reporting an issue, include the loader version, affected character, steps to reproduce, and the relevant log. Review the log before sharing it.

## Development

- [Build instructions](docs/BUILD.md)
- [Validation and known limits](docs/VALIDATION.md)
- [Changelog](CHANGELOG.md)

## License

JOA source code is released under the [MIT License](LICENSE). Game imagery and third-party material remain the property of their respective rights holders.

## Credits

Built on the clothing research and testing experience gained from [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore). Thanks to the community for testing and feedback.
