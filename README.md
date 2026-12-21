# Midnight94 3.0

Synths and effects by [midnight94](https://github.com/midnightops94/open-field-midnight94) for **OP-1 Field 1.7.3+0**. Install [Open-Field](https://github.com/LaP0573/open-field/blob/main/docs/guide.md) separately. This branch holds the current public packs, not private test builds.

[Open-Field installer](https://lap0573.github.io/open-field/) · [Release notes](RELEASE-NOTES.md) · [Exact file manifest](MANIFEST.json) · [3.0 quick reference (original release)](docs/Midnight94-3.0-Quick-Reference.pdf)

## Current stable downloads

Versions and file sizes below refer to this branch. Most installer listings follow stable; pinned listings may update separately. The versions in this table are the current direct downloads.

### Synths

| Pack | Download version | Bytes |
| --- | ---: | ---: |
| Bark | [32](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/bark.pack) | 426,312 |
| Fret | [22](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/fret.pack) | 295,009 |
| Optic | [31](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/optic.pack) | 162,654 |
| Organ | [10](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/organ.pack) | 167,018 |
| Plonk | [14](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/plonk.pack) | 61,281 |
| SID | [12](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/sid.pack) | 48,985 |
| Virus | [13](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/virus.pack) | 28,486 |
| Wave | [27](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/wave.pack) | 198,393 |

### Effects

| Pack | Download version | Bytes |
| --- | ---: | ---: |
| Ampig | [17](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/ampig.pack) | 159,490 |
| Cube | [15](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/cube.pack) | 25,481 |
| Orbit | [25](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/orbit.pack) | 59,574 |
| Pong | [42](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/pong.pack) | 334,771 |
| Skatter | [16](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/skatter.pack) | 154,477 |
| Split | [12](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/split.pack) | 60,009 |
| Squash | [16](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/squash.pack) | 65,401 |
| Syrup | [18](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/syrup.pack) | 232,271 |
| Dialup | [25](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/dialup.pack) | 50,939 |
| Tremvelo | [10](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/tremvelo.pack) | 276,441 |
| Ayahuasca | [13](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/ayahuasca.pack) | 152,864 |
| Room | [24](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/stable/packs/room.pack) | 457,600 |

## Compatibility

**[Ayahuasca 13](manuals/ayahuasca/manual.md)** puts the full fuzz sweep on Ochre. Orange reaches full wet at 80 and widens the stereo motion above it. Use the direct download here for 13. The Open-Field installer lists a separately pinned version.

**[Fret 22](manuals/fret/manual.md)** has one Fret entry. Turn Blue for Attack and click Blue for strings. Choose a factory sound beginning with 22 to try the new controls.

**Wagon support:** Ayahuasca, Cube, Pong, Room, Skatter, Split, Squash and Syrup show their own controls in compatible hosts and keep settings separate by instance. The Wagon release was tested with Insert 17 and FX Train 33.

**Master FX M1/M2 recall:** Ayahuasca, Cube, Dialup, Pong, Skatter, Split, Squash, Syrup and Tremvelo now save and recall separate settings. Hold M1 or M2 and turn an encoder to save. Hold again to recall, then release to return to your live settings. Room 24 already passes. Orbit and Ampig are unchanged.

These updates were checked with **Open-Field 0.54 / Base 82** in the OP-1 Field 1.7.3+0 emulator, not on physical hardware. The manifest records the original 3.0 release baseline separately.

## Install

1. Back up your current packs, presets and any files in the two destination folders below. Check for names that differ only in capitalization.
2. Download the current files from `packs/` or select the devices in the Open-Field installer. In Disk mode, copy each selected `.pack` to `user/pk/` on the Field. The existing `Midnight94-2.0-Field.zip` is the original 2.0 snapshot and does not contain these later pack updates. Copy the chosen companion files to their matching paths in `user/pf/optic-3/` and `user/pf/wave-banks/`. Keep existing files with different names. A different file at the same destination can be replaced, so save a copy before confirming.
3. Leave Disk mode and restart. Choose a synth through Shift + T1 or an effect through Shift + T3 in Instrument or Master. In Optic and Wave, click the blue encoder to browse, turn it to move, click it again to choose and use Orange click to go back.
4. To roll back, restore your previous pack files and any same-path companions from backup. Remove only the companion files you added. Keep any file referenced by a saved sound you still use.

The Open-Field catalog supplies the files beside Optic and Wave when their listings include them. A local `+` pack upload sends only the pack. Catalog companion transfers require base 52 or newer. On an older setup, update Open-Field first and reconnect after it restarts. Use smaller batches if the installer reports a lower available limit. [Catalog companion rules](https://github.com/LaP0573/open-field/blob/25caaab406da7d3ea96a781cd769f8badddcbb86/docs/catalog.md#files-for-the-packs-folders)

All 20 current packs are in [packs/](packs/), including Optic 31. Its eight companion files are unchanged and available in [companions/optic-3/](companions/optic-3/).

**Updating Bark or Fret?** Back up the old packs and any saved sounds before replacing them. [Bark 32](manuals/bark/manual.md) needs Base 65 or later. Existing presets keep their saved T2 Volume. Bark 31 plays 140B sounds as Mk V, so avoid resaving them in 31. Older Fret sounds can change on 22. Fret Plus sounds are silent on 22. Use [Fret 21](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/7c68f903736347901e3a1e656cccda4b21f0a3c6/packs/fret.pack) to play them. Save edits under new names. To return to the old versions, restore both your original packs and any backed-up sounds. [Previous stable snapshot](https://github.com/midnightops94/open-field-midnight94/tree/4f1bc926c0b9c0b1f7658d29f68dc0001b4659ee).

## Starter sounds

- **Optic** includes Choir in the pack. Its four companion instruments are **C5 Grand**, **Felt Upright**, **Spanish Nylon** and **Wurlitzer EP200**, each with one SFZ and one WAV in **Optic - 3**. C5 Grand keeps its existing `C5 Grand Single` filenames for compatibility with saved sounds. If you installed the older manual C5 too, use the folder shown in the picker to distinguish them.
- **Wave** includes eight built-in wavetables for its factory presets. The eight companion wavetables are Late Night Tenor, Plastic Alto, Cup Mute, Bottle Mouth, Tape Choir, Bowed Cymbal, AM Ghost and Rubber Teeth. Wave labels folder sources separately from built-in banks.

See [release notes](RELEASE-NOTES.md), [sample and source credits](CREDITS.md), [build instructions](BUILD.md) and the [exact file manifest](MANIFEST.json). Redistribution terms are in [LICENSE](LICENSE) and [LICENSES](LICENSES/).
