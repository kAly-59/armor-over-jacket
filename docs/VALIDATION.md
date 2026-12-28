# Validation

Version 1.1.1 changes the project, DLL and log names only. The gameplay logic is unchanged from v1.1.0.

## Jacket variants in 1.1.0

Gameplay testing during development covered Jason and Lucia with saved jacket styles. Automated tests cover variants on the same jacket model, independent companion state, switching, rejection of mismatched records and the unchanged armor argument. The release build excludes the alpha style polling and raw outfit dumps.

## In-game testing

Alpha.30 and beta.1 were tested in-game by the author. The beta.1 session confirmed the reported jacket retention when wearing armor, separate tracking for Jason and Lucia, and no observed regression during that session. Stable v1.0.0 promotes the beta.1 behavior unchanged. Broader compatibility with other loaders, game versions and outfits is not yet verified.

## Automated tests

The v1.0.0 development report recorded 87 passing simulated scenarios and 21 accessory checks. These tests use simulated game memory rather than launching GTA VI. The original shipped x64 DLL was independently checked against the recorded SHA-256 and its PE-format properties.

v1.0.1 changes naming and version reporting only. A fresh `make test` passed all 87 simulated scenarios and the PE checks; this particular build has not yet been re-tested in-game.

## Limitations

- AOJ and AJR are mutually exclusive. Install only one.
- Begin with the jacket equipped and armor removed; AOJ cannot infer a jacket that was already absent at startup.
- Unsupported or ambiguous outfits may remain unchanged.
- Logs describe equipment state, not the rendered geometry or absence of clipping.
- Close and restart the game before replacing or removing the DLL.
- No measured performance or compatibility guarantee across all hardware, loaders or game builds.
