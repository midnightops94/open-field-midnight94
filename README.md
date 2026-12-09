# Midnight94 3.0

Synths and effects by [midnight94](https://github.com/midnightops94/open-field-midnight94) for **OP-1 Field 1.7.3+0 with Open-Field 0.35, base 53 and the N2 loader**. Install Open-Field separately before copying the packs. [Open-Field setup](https://github.com/LaP0573/open-field/blob/25caaab406da7d3ea96a781cd769f8badddcbb86/docs/guide.md)

**Synths** · Bark, Fret, Optic, Organ, Plonk, SID, Virus, Wave  
**Effects** · Ampig, Cube, Orbit, Pong, Skatter, Split, Squash, Syrup

## What’s new in 3.0

**Rebuilt sound engines:** Bark now features the Rhodes Mk V alongside four other electric pianos. Fret has revoiced electric bass sounds, new presets and Lake Green artwork.

**Effect updates:** Pong, Orbit, Cube, Skatter, Syrup and Squash. Existing listings follow the stable branch.

**New effects:** Dialup, Tremvelo, Ayahuasca and Room. These packs can be installed manually from this repository; their installer listings require the Open-Field catalog PR to merge.

[3.0 Quick Reference](docs/Midnight94-3.0-Quick-Reference.pdf) · [Release notes](RELEASE-NOTES.md)

## Install

1. Back up your current packs, presets and any files in the two destination folders below. Check for names that differ only in capitalization.
2. Download the current files from `packs/` or select the devices in the Open-Field installer. In Disk mode, copy each selected `.pack` to `user/pk/` on the Field. The existing `Midnight94-2.0-Field.zip` is the original 2.0 snapshot and does not contain these later pack updates. Copy the chosen companion files to their matching paths in `user/pf/optic-3/` and `user/pf/wave-banks/`. Keep existing files with different names. A different file at the same destination can be replaced, so save a copy before confirming.
3. Leave Disk mode and restart. Choose a synth through Shift + T1 or an effect through Shift + T3 in Instrument or Master. In Optic and Wave, click the blue encoder to browse, turn it to move, click it again to choose and use Orange click to go back.
4. To roll back, restore your previous pack files and any same-path companions from backup. Remove only the companion files you added. Keep any file referenced by a saved sound you still use.

The Open-Field catalog supplies the files beside Optic and Wave when their listings include them. A local `+` pack upload sends only the pack. Catalog companion transfers require base 52 or newer. On an older setup, update Open-Field first and reconnect after it restarts. Use smaller batches if the installer reports a lower available limit. [Catalog companion rules](https://github.com/LaP0573/open-field/blob/25caaab406da7d3ea96a781cd769f8badddcbb86/docs/catalog.md#files-for-the-packs-folders)

The stable repository retains Optic 19 at `packs/optic.pack`; the Open-Field catalog lists Optic as a separately pinned update with the same eight companion files. Use the catalog for the current Optic release.

**Updating Bark or Fret?** Back up the old packs and any saved sounds before replacing them. The new Bark installs at the same filename; old sounds can interpret some controls differently. Fret’s old Tube selection now plays through Fliptop. To return to the old versions, restore both your original packs and any backed-up sounds. [Previous stable snapshot](https://github.com/midnightops94/open-field-midnight94/tree/4f1bc926c0b9c0b1f7658d29f68dc0001b4659ee).

## Starter sounds

- **Optic** includes Choir in the pack. Its four companion instruments are **C5 Grand**, **Felt Upright**, **Spanish Nylon** and **Wurlitzer EP200**, each with one SFZ and one WAV in **Optic - 3**. C5 Grand keeps its existing `C5 Grand Single` filenames for compatibility with saved sounds. If you installed the older manual C5 too, use the folder shown in the picker to distinguish them.
- **Wave** includes eight built-in wavetables for its factory presets. The eight companion wavetables are Late Night Tenor, Plastic Alto, Cup Mute, Bottle Mouth, Tape Choir, Bowed Cymbal, AM Ghost and Rubber Teeth. Wave labels folder sources separately from built-in banks.

See [release notes](RELEASE-NOTES.md), [sample and source credits](CREDITS.md), [build instructions](BUILD.md) and the [exact file manifest](MANIFEST.json). Redistribution terms are in [LICENSE](LICENSE) and [LICENSES](LICENSES/).
