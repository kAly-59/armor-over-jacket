# 1.2.0

## What's new

Supports all 12 standard Body Armor variants in VISE 1.2.0 (8 for Jason and 4 for Lucia). VISE is optional.

> [!WARNING]
> **Motocross Chest Guard** is unsupported. Equipping it through VISE may remove your jacket. Re-equip your saved outfit without armor and wait 5 seconds before equipping standard body armor again.

## Installation

Close the game and loader, then replace `ArmorOverJacket.dll` in your `mods` folder. Remove any older AOJ DLLs. Do not use AOJ and Auto Jacket Restore together.

# 1.1.1

- Renamed the mod to Armor Over Jacket (AOJ). The new files are `ArmorOverJacket.dll` and `ArmorOverJacket.log`.
- Remove `JacketOverArmor.dll` or `JacketArmorLayer.dll` before updating. Gameplay is unchanged from v1.1.0.

# 1.1.0

- Remember the selected jacket style separately for Jason and Lucia.
- Preserve the original armor variant while applying the saved jacket variant.
- Remove alpha clothing dumps and continuous style diagnostics. Keep compact equipment status logs.

# 1.0.1

- Renamed the standalone DLL to `JacketOverArmor.dll` and the log to `JacketOverArmor.log` to match the project name.
- Updated version reporting, build and installation instructions. No gameplay changes from v1.0.0.
- Remove the old `JacketArmorLayer.dll` before updating.

# 1.0.0

First stable release. Promotes the tested beta.1 implementation unchanged. Includes independent jacket tracking for Jason and Lucia, accessory matching, and compact logs. Requires initial jacket observation before armor is equipped.

# 0.1.0-beta.1

Retain alpha.30 solo, partner and accessory matching. Restrict fast sampling, raw dumps and diagnostic scans to the test build. Log outfit changes and hook status. Compare shipping and instrumented DLLs in 87 simulations.

# JacketArmorLayer 0.1.0-alpha.30

Experimental simultaneous layering. Start with both characters nearby, jackets on and armor off. Wait five seconds before equipping armor. Do not load AJR. DUAL BASE reports both cached jackets. Names inferred from the Lucia-first test. Routing uses model signatures, armor and matching outfit rows. No retroactive repair of missing jackets. Solo mode retains legacy matching. Run make test for simulated checks including tests/dual.c.

## Previous versions

# JacketArmorLayer 0.1.0-alpha.29

Read-only partner discovery using AJR model signatures and two stable outfit reads. DUAL lines identify both roles and report partner equipment. Only the controlled character has active layering. Run without AJR. Test with both nearby and switch twice.

## Previous versions

# JacketArmorLayer 0.1.0-alpha.28

Dynamic matching now tracks four observed accessory categories independently.
Allow changes to eyewear and three headwear slots, one item per category.
Keep the original checks for other clothing, duplicate jackets and current identity.
Single active player, no AJR. Other categories remain unverified.

87 simulated cases, 7 glasses checks and 14 headwear checks.
Run tests/headwear.py with the external alpha.27 001937 log after make test.
The two failed snapshots use the baseline jacket to reconstruct pre-filter input.
Matching tests do not establish actual rendering. In-game verification pending.

## History

# JacketArmorLayer 0.1.0-alpha.27

Allow a single eyewear slot to change during a dynamic armor rebuild.
When the exact active jacket already exists in the dynamic source, forward armor only
and authorize preservation of the matching pair. Reject unrelated or duplicate jackets.
Keep the existing verified profiles and player identity checks. One active player, no AJR.
87 simulated scenarios and 7 matching checks using reconstructed rows from the
alpha.26 log (tests/glasses.py with the external 000203 log after make test).
27 executable anchors checked. In-game verification pending, including native removal.
Other accessory categories and simultaneous control are outside this change.

## History

# JacketArmorLayer 0.1.0-alpha.26

Dynamic fallback for unknown variants on the active player. Retains alpha.25 profiles.
Requires a stable unarmored baseline with one B82D0DBA jacket, a recognized armor ID,
matching identity and exact non-jacket item/category pairs in any order.
Permits one extra unclassified item. Checks the resulting descriptor again.
Unknown variants with missing or changed pieces pass through. Shared cache
ownership remains unproven. Single player, one active character, no AJR.

87 simulated scenarios. Five matching checks using the alpha.25 log
with python3 tests/replay.py PATH_TO_LOG after make test. The log is external.
These checks use observed final item lists as proxies for builder rows.
Live validation pending. Wait eight seconds with armor off after switching.
Test both characters and check protection and jacket visibility after removal.

## Previous versions

## 0.1.0-alpha.25
- Alpha.24 validated Jason before and after character switch in game.
- Add Lucia's newly observed source/descriptor variant with the verified native argument profile.
- Add Jason's native-existing jacket/armor variant without duplicate insertion; scope filter to the authorized exact pair.
- 87 simulated scenarios and 27 matching executable anchors. Real game test pending.
- Single-character switching prioritized; simultaneous control deferred.

## 0.1.0-alpha.24
- Alpha.23 live log confirms rearm and two cycles on Jason, but rejection of the new recipe after returning from Lucia.
- Select the active stable jacket and matched observed recipe; cover alternate Jason return variant, three observed additional jackets and second armor ID.
- Scoped layer selection uses the matched native insertion and active ped/model/body/ECS identity.
- Unknown source pack, gender, keys or record counts pass through; new profile compatibility is experimental.
- Single-character switching prioritized; simultaneous control deferred.
- 82 simulated scenarios, 27 executable anchors. Real game test pending.

## 0.1.0-alpha.23
- Alpha.22 validated in game: three successful armor cycles.
- Functional gate disarms and rearms on a stable return to the verified profile.
- Broader observation of unknown outfits, including other jacket categories and character body IDs.
- Unknown profiles are observation-only, not yet functional compatibility.
- 76 simulated scenarios; 27 executable anchors verified. Real game test pending.

## 0.1.0-alpha.22
- Alpha.21 live evidence: jacket and armor coexist, first armor-off retains jacket; second armor-on hit the one-attempt latch.
- Repeat eligible fresh recipe insertion, retaining exact pair checks and duplicate-prefix rejection.
- Separate functional gate lifetime from bounded diagnostic logging.
- Disarm on stable incompatible clothing, identity change or conflicting AJR.
- 73 simulated cases and 27 matching executable anchors. Real game test pending; exact outfit only.

## 0.1.0-alpha.21
- Live alpha.20 evidence: native jacket and armor insertion succeeds, then the native duplicate filter removes the jacket.
- Exact-pair scope and single selective duplicate-disable bypass, preserving original behavior for all other operations.
- 71 simulated cases and 27 matching executable anchors; in-game validation pending.
- No generalized support or armor-off restoration yet.

## 0.1.0-alpha.20
- Alpha.19 live evidence rules out removal by the observed deduplication stage.
- Experimental native recipe insertion for the exact tested jacket, armor, and pull.
- One guarded attempt; original armor add stays last. Retain downstream diagnostics.
- 65 simulated cases; real game test pending. PB-off jacket restoration not implemented.

## 0.1.0-alpha.19
- Live alpha.18 evidence isolates the exact jacket/armor substitution in the queued outfit descriptor.
- A single verified call site observes the real descriptor deduplication pass before and after the original call, including the full request key.
- Guarded native observation only; no outfit changes or equip calls. Existing queue diagnostics retained.
- 59 simulated cases; actual game test pending.

# Changelog

## 0.1.0-alpha.18 — 2026-12-27
- Alpha.17 confirmed two alternating local outfit request keys and matching rebuilt clothing records.
- Follow the verified producer descriptor pointer; capture both declared source arrays with bounded double reads, queue/owner revalidation, and explicit record-to-definition join counts.
- 53 simulated scenarios; ten signatures checked against the supplied PE. No game calls, writes, hooks or functional layering fix.

## 0.1.0-alpha.17 — 2026-12-27
- Fix missing hexadecimal digit at two offline vector fingerprint RVAs (03999B5D and 03999D01); verified byte match and instruction boundaries against supplied PE.
- Independent gates prevent unrelated queue/array observations being disabled by another mismatch. Add queue progress and diagnostic counters.
- 49/49 simulated scenarios passed; six exact fingerprints checked against supplied PE. Game validation pending; no writes, hooks, game calls, or layering fix.

## 0.1.0-alpha.16 — 2026-12-27
- Analyze the user-provided exact PE build offline; confirm live vector count/capacity, 0x160 record stride, and inline word count. Old trailing-byte matches were not proof of active contents.
- Add validated active-record reads and sequence-checked equipment/secondary request ring observation, restricted to local ped; do not consume queue entries.
- Skip repeated generic scan when new layout fingerprints match; retain guarded legacy fallback otherwise.
- 47/47 simulated scenarios passed. Native game validation pending, no game writes, calls, hooks, or claimed layering fix.

## 0.1.0-alpha.15 — 2026-12-27
- Alpha.14 live report: 20 contiguous known baseline item IDs at +60/stride8; second raw header +340 changes during the same transitions. Graph instability exhausted legacy event quota.
- Add independently sampled dual header lanes with bounded chunk reads and exact item-pair evidence; follow up even if the header remains unchanged.
- Keep stable graph paths while discarding changed descendants; cap same-header retry count.
- 43/43 simulated scenarios passed; game validation pending. No game calls, hooks or writes.

## 0.1.0-alpha.14 — 2026-12-27
- Alpha.13 confirmed full static scan; candidate reset functions are not proof of rebuild ownership. Retained BODYUPPER hash found in one reference.
- Expand bounded reference graph to late offsets, depth two, parent provenance, deduplication and full stable-node reread.
- Match all baseline item IDs and baseline definition pointers; report observed on/off test completion.
- 41 simulated scenarios; game validation pending. No game writes, calls or hooks.

## 0.1.0-alpha.13 — 2026-12-27
- Combine prior marker/topology diagnostics with bounded executable-section writer-candidate scan.
- Search direct and +C8-relative marker field operands, group via runtime-function table and rank co-occurring patterns; log contexts and scan coverage.
- No repeat equipment test required for static scan; no hooks/game calls/writes. Candidate patterns not proven instructions or execution.
- 39/39 simulated scenarios passed; game validation pending.

## 0.1.0-alpha.12 — 2026-12-27
- Alpha.11 live report: 2400 accepted samples, five outfit transitions with full definition/record pointer replacement, and an observed raw +330/+334/+338 precursor.
- Add nominal 10ms marker polling, bounded double-read reference capture, one-level readable data candidate inspection, exact hash/pointer matching and stability checks.
- Keep alpha.11 topology sampling and read-only import allowlist; no semantic inference, writes, hooks, game calls, or layering fix.
- 33/33 simulated scenarios passed; game validation pending.

## 0.1.0-alpha.11 — 2026-12-27
- Alpha.10 live test: five armor activations while monitoring, zero calls at both pre-removal sites.
- Remove hooks, patch imports, assembly and game code modification entirely.
- Add bounded nominal 50ms topology observation, compare count, block pointers, definition/record pointers and selected clothing identities.
- Revalidate owner and table, record gaps, recovery, reuse and sampling limits. Preserve slow snapshots.
- 26/26 simulated cases passed; game validation pending. No automatic layering.

## 0.1.0-alpha.10 — 2026-12-27
- Alpha.9 retest recorded six armor activations within observation but zero active entries at both upstream branch sites.
- Retarget both guarded CALLs to the shared item-index lookup just before candidate removal, with verified register context.
- Record incoming item, selected R12/R15 entry, independently validated category, expected MetaPed+C8 correlation and pre-filter counters.
- Original calls forwarded, no outfit writes; observation does not prove removal. Retain 60-second cleanup and bounded sampling.
- 36/36 simulated scenarios passed; native Windows and in-game validation pending.

## 0.1.0-alpha.9 — 2026-12-27
- Alpha.8 in-game log confirmed both hooks installed/restored, but no matching events.
- Count every active call per site before the original exact pointer filter; add progress and final counters.
- Separate bounded rejected-call samples (two/site/second) with category hashes, jacket/armor flags and raw pointer comparisons; ownership remains unproven.
- Keep existing two guarded branches, original arguments/results, 60-second cleanup and no equipment writes.
- 34/34 simulated scenarios passed, including five new pre-filter sampling/counter cases. Game test pending.

## 0.1.0-alpha.8 — 2026-12-27
- Switch from static read-only scan to temporary observation of two verified category-removal branch sites.
- Forward unchanged arguments and original destinations; no outfit manipulation.
- Guarded aligned atomic displacement patches with near RX relays, bounded event buffer, local player filtering, automatic disable/restore.
- 29/29 simulated scenarios passed (suite adapted to live observation), including executing synthetic branch sites and rollback cases. Native Windows/game validation pending; code modification risk.

## 0.1.0-alpha.7 — 2026-12-27
- Focus on two armor-specific references observed in alpha.6 and verified tail-jump target.
- Validate anchor fingerprints, resolve runtime-function boundaries from mapped PE exception metadata where available, and capture bounded context otherwise.
- Replace broad field/category scans with target-specific direct call/jump pattern evidence and coverage.
- 34/34 simulated scenarios passed (suite updated for targeted scan). Read-only diagnostic; no automatic layering, game testing pending.

## 0.1.0-alpha.6 — 2026-12-27
- Alpha.5 disproves simple +0x1C equality rule: retained hoodie/T-shirt share armor value.
- Explicit category-pair transition output.
- Verify category removal path signatures including subobject +C8 and count +98 = primary +160.
- Read-only call-site and category literal candidates; bounded readonly data neighbor search.
- 30/30 simulated scenarios passed. No automatic layering, game testing pending.

## 0.1.0-alpha.5 — 2026-12-27
- Alpha.4 user confirmed hoodie and armor visible together with HUD protection active.
- Compare verified database +0x1C and +0x20 fields for removed and retained garments versus armor; preserve baseline metadata.
- Record transient versus settled transitions separately.
- Incremental bounded executable-section search for potential references after known lookup call patterns, not decoded or proven semantics.
- 25/25 simulated scenarios passed. Read-only diagnosis; no layering fix yet. In-game verification pending.

## 0.1.0-alpha.4 — 2026-12-27
- Return to strictly read-only diagnostic after alpha.3 in-game outfit corruption and armor loss.
- Compare settled unarmored and armored primary lists with exact item/category multiset differences; classify upper-body categories.
- Reset stale baselines; report missing baseline explicitly.
- Collect optional fingerprint-gated item and global exclusion records (not pairwise compatibility), and bounded additional MetaPed header.
- 19/19 simulated scenarios passed. In-game verification pending; no automatic layering.

## 0.1.0-alpha.3 — 2026-12-27
- Experimental mode 0 through the existing guarded equip wrapper; no new child routine calls.
- Require exact four-chunk inner routine fingerprint; reject changed builds or changed code before calls.
- One queued attempt per session, observe armor and both lists for up to eight seconds; stop on loss or uncertainty.
- Record alternate-branch evidence for debugging.
- 25/25 simulated scenarios passed. In-game outcome pending.

## 0.1.0-alpha.2 — 2026-12-27
- Abandon normal equipment path after five confirmed armor losses in alpha.1.
- Remove all game function calls and hooks, including VirtualProtect import.
- Compare primary and secondary MetaPed lists, capture selected metadata and bounded routine evidence.
- 14/14 simulated scenarios passed; in-game diagnostic pending. No jacket restoration in this build.

## 0.1.0-alpha.1 — 2026-12-27
- Separate experimental DLL and log; AJR 1.1.2 unchanged.
- Track previous jacket and attempt a guarded single equip while armor is equipped.
- Log exact clothing record coexistence, armor loss and missing jacket, without forcing a retry.
- Inherited exact loader profile checks and conflict rejection.
- 23 simulated scenarios passed. In-game verification pending.
