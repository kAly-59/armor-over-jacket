# Armor Over Jacket (AOJ)

![Armor Over Jacket — Jason wearing body armor over the same jacket, closed and open](media/aoj-banner.webp)

<p align="center">
  <img alt="Version" src="https://img.shields.io/badge/version-1.2.0-blue?style=for-the-badge">
  <a href="https://github.com/kAly-59/armor-over-jacket/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/kAly-59/armor-over-jacket/total?color=7057a8&amp;style=for-the-badge"></a>
</p>

A small quality-of-life mod for **GTA VI on PC** that keeps your jacket equipped when you put on body armor, allowing both pieces to remain visible together. It works for both Jason and Lucia, including your companion when you are together.

Prefer to restore your jacket only after removing body armor? Check out [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore).

> [!IMPORTANT]
> **AOJ and [Auto Jacket Restore (AJR)](https://github.com/kAly-59/auto-jacket-restore) are not compatible with each other.** Choose one mod only. Remove the other mod's DLL from your `mods` folder before starting the game.

## See it in action

![Jason and Lucia wearing jackets with body armor](media/aoj-demo.gif)

## Features
- Supports Jason and Lucia, individually or together.
- Keeps eligible jackets equipped alongside body armor.
- Preserves the open or closed style of supported jackets when equipping and removing body armor.
- Independent jacket tracking for both characters, including your companion.
- Supports character switching and repeated armor equip and removal cycles.
- Compatible with VISE v1.2.0 body armor and tested jackets from Leonida Outfitters v2.3.3.
- Standalone Windows x64 DLL.
- No VISE dependency for standard gameplay.

## Mod compatibility: VISE & Leonida Outfitters

**AOJ v1.2.0 or later is required for VISE body armor support.** VISE is optional for standard gameplay.

Supports all 12 standard body armor variants in VISE v1.2.0 (8 for Jason and 4 for Lucia). I tested VISE v1.2.0 with AOJ v1.2.0 on Tequila v0.8.1 only.

| Mod | Status |
| --- | --- |
| [VISE v1.2.0](https://github.com/letilav0/VISE) | **Tested in-game** |
| [Leonida Outfitters v2.3.3](https://github.com/SirReborn/leonida-outfitters) | **Tested in-game** with multiple jackets on Jason |

> [!WARNING]
> **Motocross Chest Guard** is unsupported. Equipping it through VISE may remove your jacket. Re-equip your saved outfit without armor and wait 5 seconds before equipping standard body armor again.

## Compatibility

| Target | Status |
| --- | --- |
| Tequila v0.8.1 | **Tested in-game** with VISE v1.2.0 |
| VODKA Continued v1.1.3 | Expected to work based on earlier AOJ tests. Not retested with v1.2.0 |
| LARP More Better (LMB) v0.9.1 | Expected to work based on earlier AOJ tests. Not retested with v1.2.0 |
| Darner v2026.12.27.1 | Expected to work based on earlier AOJ tests. Not retested with v1.2.0 |
| Other game builds or loaders | Not yet verified |

Using a different loader or game build? Please let me know by [opening an issue](https://github.com/kAly-59/armor-over-jacket/issues).

## Installation
1. Close the game and its loader.
2. Download [`ArmorOverJacket.dll`](https://github.com/kAly-59/armor-over-jacket/releases/latest/download/ArmorOverJacket.dll) from the [latest release](https://github.com/kAly-59/armor-over-jacket/releases/latest).
3. Remove any older AOJ DLL (including `JacketOverArmor.dll` and `JacketArmorLayer.dll`) or `AutoJacketRestore.dll` from the loader's `mods` directory, then place the new DLL there. Install only one jacket mod.
4. Start the game normally.
5. A log named `ArmorOverJacket.log` is written by the mod. If reporting an issue, include the loader version, affected character, steps to reproduce, and the relevant log. Review the log before sharing it.

## Uninstallation
To uninstall, close the game and delete the DLL from `mods`. A full restart is required when replacing or removing the mod.

## License
AJR source code is released under the [MIT License](LICENSE).

## Credits
Thanks to the authors of [Kerosene](https://kerosene.gg/research/peds/metaped/), which I used during development.
