# Armor Over Jacket (AOJ)

![Armor Over Jacket — Jason wearing body armor over the same jacket, closed and open](media/aoj-banner.webp)

![Version](https://img.shields.io/badge/version-1.2.0-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-555)
![Dependencies](https://img.shields.io/badge/VISE-not%20required-success)
![Tests](https://img.shields.io/badge/mock%20tests-87%2F87-success)

A small quality-of-life mod for GTA VI that keeps your jacket equipped when you put on body armor, allowing both pieces to remain visible together. Works for both Jason and Lucia, including your companion when you are together.

Prefer to restore your jacket only after removing body armor? Check out [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore).

> [!IMPORTANT]
> **AOJ and [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore) are not compatible with each other.** Choose one mod only. Remove the other mod's DLL from your `mods` folder before starting the game.

## VISE compatibility

Supports all 12 standard Body Armor variants in VISE 1.2.0 (8 for Jason and 4 for Lucia). VISE is optional.

> [!WARNING]
> **Motocross Chest Guard** is unsupported. Equipping it through VISE may remove your jacket. Re-equip your saved outfit without armor and wait 5 seconds before equipping standard body armor again.

## See it in action

![Jason and Lucia wearing jackets with body armor](media/aoj-demo.gif)

*Gameplay demonstration I recorded with Jason and Lucia: their jackets remain equipped when body armor is worn.*

## Features

- Preserves the open or closed style of supported jackets when equipping and removing body armor.
- Keeps eligible jackets equipped alongside body armor.
- Independent jacket tracking for Jason and Lucia, including your companion when both protagonists are together.
- Supports character switching and repeated armor equip and remove cycles.
- Handles supported glasses and headwear changes without deliberately replacing those accessories.
- Compact logs that report equipment changes.
- Single DLL installation.

## Compatibility

**AOJ v1.2.0 or later is required for VISE body armor support.** VISE is optional for standard gameplay. I tested VISE v1.2.0 with AOJ v1.2.0 on Tequila v0.8.1 only.

| Loader | AOJ v1.2.0 status |
| --- | --- |
| Tequila v0.8.1 | Tested in-game with VISE v1.2.0 |
| VODKA Continued v1.1.3 | Expected to work based on earlier AOJ tests. Not retested with v1.2.0. |
| LARP More Better v0.9.1 | Expected to work based on earlier AOJ tests. Not retested with v1.2.0. |
| Darner v2026.12.27.1 | Expected to work based on earlier AOJ tests. Not retested with v1.2.0. |
| Other game builds or loaders | Not yet verified |

### Tested hardware

- CPU: AMD Ryzen 5 5600
- GPU: NVIDIA GeForce RTX 5070 (12 GB VRAM)
- OS: Windows 11

This is my test setup, not a minimum requirement. Compatibility reports for other hardware are welcome.

## Installation

1. Close the game and its loader.
2. Download [`ArmorOverJacket.dll`](https://github.com/kAly-59/armor-over-jacket/releases/latest/download/ArmorOverJacket.dll) from the [latest release](https://github.com/kAly-59/armor-over-jacket/releases/latest).
3. Remove any older AOJ DLL (including `JacketOverArmor.dll` and `JacketArmorLayer.dll`) and Auto Jacket Restore (AJR) from the loader's `mods` directory and place the new DLL there.
4. Start the game normally.

Begin with your jacket on and armor off. For dual-character play, bring both protagonists together and wait five seconds before equipping armor. AOJ will attempt to keep the recognized jacket equipped when the armor is worn.

To uninstall, close the game and delete the DLL from `mods`. A full restart is required when replacing or removing the mod.

## Behavior and limitations

AOJ tracks an eligible jacket separately for each protagonist. A jacket already missing at startup cannot be inferred. Unsupported or ambiguous outfits may remain unchanged; clipping or unexpected visual behavior is possible. The log describes equipment state rather than rendered geometry.

A log named `ArmorOverJacket.log` is written by the mod. If reporting an issue, include the loader version, affected character, steps to reproduce, and the relevant log. Review the log before sharing it.

## Development

- [Build instructions](docs/BUILD.md)
- [Validation and known limits](docs/VALIDATION.md)
- [Changelog](CHANGELOG.md)

## License

AOJ source code is released under the [MIT License](LICENSE). Game imagery and third-party material remain the property of their respective rights holders.

## Credits

Built on the clothing research and testing experience gained from [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore). Thanks to the community for testing and feedback.
