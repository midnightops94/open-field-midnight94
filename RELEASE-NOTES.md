# Midnight94 3.0

Four new effects, two rebuilt engines, and six effect updates.

## Virus 17

Shape changes the Classic cell outline and balances the three oscillators in Stacked. Drive roughens and warms the rim. Gray moves the filter curve, and Shift + gray adjusts resonance on the same curve. The Shift labels and diagrams follow the encoder colors.

The engine uses fewer cycles in the tested six-voice cases. Virus keeps the +5 dB post-Drive trim from version 13. Existing presets, saved Volume, control ranges and Blue mode selection carry over. Back up your sounds first. A fresh installation adds eight factory sounds, which can need one more restart to appear. Existing sounds with the same names stay in place.

Tested in the OP-1 Field 1.7.3+0 emulator with Open-Field 0.56 Base 85. The Blue click takes effect on a display update. The exact audio block can vary with scheduling. Physical-device and USB-audio timing remain unverified.

See the [Virus manual](manuals/virus/manual.md). To roll back, restore [Virus 13](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/58cf764acd890424fc4efe3f163e289f14203f7a/packs/virus.pack) at `user/pk/virus.pack`, restart and check the saved mode and T2 Volume. Restore your matching sounds from backup if needed.

## Fret 22

One Fret in the picker. Turn Blue for Attack and click Blue for strings. The 12 new factory sounds start with 22. Back up sounds first. Earlier Fret sounds can change. Fret Plus sounds are silent on 22 and need version 21. Save edits under new names. Keep version 21 for older sounds.

Click Ochre for pickup type. Turn Gray for Mute and Orange for Amp. See the [Fret manual](manuals/fret/manual.md).

The pack keeps the regular Fret name. Older files stay on disk. Fret 20 and the original Fret in 21 use different controls. Avoid resaving old sounds on 22 or new sounds on 21. To roll back, restore [Fret 21](https://raw.githubusercontent.com/midnightops94/open-field-midnight94/7c68f903736347901e3a1e656cccda4b21f0a3c6/packs/fret.pack) at `user/pk/fret.pack` and your matching backup. Tested in the OP-1 Field 1.7.3+0 emulator.

## Fret 21

Choose Fret Plus for Attack on Blue. Click Blue to change strings independently of your touch. Click Ochre to change pickups. Mute and Amp each sweep through one continuous control. Fret keeps the old sounds and controls. Version 20 cannot play Fret Plus sounds. Do not resave them on 20.

One regular fret.pack supplies both picker entries. Fret 20 files keep the original renderer, artwork, controls and twelve factory sounds. The update leaves them in Fret. Start Fret Plus in a spare synth slot and save under a new name. Tested in the OP-1 Field 1.7.3+0 emulator.

Back up your sounds and original pack before replacing `user/pk/fret.pack`. For a full rollback, restore [Fret 20](https://github.com/midnightops94/open-field-midnight94/blob/ab0320ae245e4947aeb9d969ae56e43f09392352/packs/fret.pack) and the matching sounds.

## Bark 32

Click Blue after Rhodes Mk V to play the Wurlitzer 140B. Try 140B Line, Velvet or Radio. Hold Shift and turn Gray to set the sound of each key press and release. A burst graphic shows the setting. Shift and Orange still set tremolo rate.

Bark 32 uses `user/pk/bark.pack` and requires Open-Field Base 65 or later. Testing on the 1.7.3+0 emulator with Base 82 preserved a player snapshot and all seven existing factory files through an upgrade and rollback. Saved T2 Volume can be higher than on a fresh install.

Back up the pack and sounds before updating. [Bark 31](https://github.com/midnightops94/open-field-midnight94/blob/bd487cc9b8110859bb62d7f7d485959d5170c0dc/packs/bark.pack) plays a new 140B sound as Mk V. Do not save over that sound in 31. Restore the matching backup to undo the update.

## Master FX M1/M2 recall update

**Ayahuasca 12**, **Cube 15**, **Dialup 25**, **Pong 42**, **Skatter 16**, **Split 12**, **Squash 16**, **Syrup 18** and **Tremvelo 10**.

Hold M1 or M2 and turn a main encoder to store that setting. Hold again to recall it momentarily; releasing returns you to your live settings. Both banks were verified separately in the Base 82 emulator. Sound and normal controls were preserved. Cube, Pong, Skatter, Split, Squash and Syrup retain their Wagon support; Room 24 already passes both recall and Wagon checks. Ampig and Orbit remain on their previous versions.

[Rollback to the previous stable packs](https://github.com/midnightops94/open-field-midnight94/tree/a3b8b1ce67f5dd6f649e2b847056937b229c5bb1/packs). No physical Field testing.

## Wagon compatibility update

**Cube 14**, **Pong 41**, **Room 24**, **Skatter 15**, **Split 11**, **Squash 15**, **Syrup 17**.

These effects now show their own controls in compatible Wagon hosts and keep settings separately for each instance. Sound and standalone controls are unchanged. Tested with Open-Field 0.54 (Base 82), Insert 17 and FX Train 33 in the OP-1 Field emulator; physical hardware was not tested.

[Previous versions](https://github.com/midnightops94/open-field-midnight94/tree/4799668f4e82d8cd7624343e7ad35b9f5edd5a7a/packs). Replace the affected pack and restart to roll back.

## Organ 10 clock budget update

- Reduce the rotary clock's shared reservation from 16,000 to 12,000 cycles per block. The engine, factory presets and controls do not change.
- Base 74 emulator stress produced byte-identical stereo output to Organ 9 and zero clock overruns. Organ 10 has not been tested on physical hardware.
- [Organ 9 rollback](https://github.com/midnightops94/open-field-midnight94/blob/bce02f8455f330866ca2f8cac59da7af27aca03e/packs/organ.pack). Replace only `organ.pack` and restart.

## Effects update: Pong 40, Dialup 24, Room 23, Squash 14

- **Pong 40:** Play straight 1/32 in Sync. The mid-blue Table readout is clearer. Comp glows red; Singles and Doubles glow cool. The paddle stays solid through extreme Spin, and the arrow follows its direction. Texture changes stay within the emulator callback budget on Instrument and Master.
- **Dialup 24:** Hold Orange for repeating dropouts; synced timing follows the selected division and free timing varies. As Damage rises, the modem casing chips and exposes the board without obstructing Time.
- **Room 23:** Low Cut now clears bass faster from the reverb tail without changing the dry attack or early reflection. Low Cut Off keeps the previous behavior.
- **Squash 14:** In Pump Free, lower Timing now speeds recovery as well as attack. There is no separate Recovery control. Lid and Cushion stay. Tight, Glue and Pump Tempo are unchanged.

These exact builds were tested on the OP-1 Field emulator, not physical hardware. The previous versions are at [the preceding stable commit](https://github.com/midnightops94/open-field-midnight94/tree/a5f0d5d3808f9db74e0d0fabfcc6981af3aadcd9/packs).

## Bark 31 key-off update

- Smooth the metallic tick at key release across all piano models and strike materials. Attacks, held tone, amp voicings, presets, and controls are unchanged.
- [Bark 30 rollback](https://github.com/midnightops94/open-field-midnight94/blob/e16314d2c63cad831f7541639631cdb5e1da4495/packs/bark.pack). Replace only `bark.pack`.

## Engine level update

- **Bark 30:** Balance the five piano models at the same Volume, with the largest lift on Mk I. Metal keeps its hard strike without the extra pitch beating on tine, reed, and pad models. The upper Wurli has a little more reed edge.
- **Fret 20:** Raise the bass engine’s output without making the Amp knob such a big volume jump. Retune factory preset levels while keeping the pickup, mute, and amp sounds distinct.
- **Optic 31:** Raise clean output by 6 dB. The lift tapers as Drive takes over to preserve full-Drive headroom. Keep the same SFZ/WAV library and import workflow.
- **Organ 9:** Balance the factory presets individually. B3 Punch now opens the list; Chapel Air keeps its long swell.
- **Plonk 14:** Raise output by 3 dB and retune the factory levels. Reduce the work needed for the Short and Long spring modes without changing their character.
- **Sid 12:** Raise output by 4.5 dB and retune the factory levels. Reduce audio processing work when the controls have settled.
- **Virus 13:** Raise output by 5 dB after Drive and rebalance factory levels, without changing Drive’s tone curve.
- **Wave 27:** Raise output by about 3.5 dB and rebalance factory levels. Keep the same factory tables and custom WAV import.

The gain updates also apply to saved sounds. Existing preset files keep their saved Volume. To roll back a pack, download it from the [previous stable snapshot](https://github.com/midnightops94/open-field-midnight94/tree/70ad3679658178b9eb776aeaecb0348b1cfba9e1/packs). No Base or firmware files are included.

## Bark 28 level update

- Raise output by 3 dB across all models and rigs. Controls, presets, artwork and Drive voicings are unchanged.
- [Download Bark 27 to roll back](https://github.com/midnightops94/open-field-midnight94/blob/a94ddf80a12eb5a149c85fbd766a4c06faec57dc/packs/bark.pack). Replace only the installed Bark pack.

## Bark 27 amp update

- DI stays nearly clean. Suitcase has rounder breakup, and Combo adds earlier midrange grit.
- Drive 00 is unchanged. Presets and controls stay the same, but saved sounds using Drive can sound different.
- [Download Bark 26 to roll back](https://github.com/midnightops94/open-field-midnight94/blob/bbf0165f272102afadd2bba60c009dec574122c4/packs/bark.pack). Replace only the installed Bark pack; no base or firmware update is needed.

## New effects

- **Dialup**: Packet-loss delay with playable gaps. Tap Orange for one dropout; hold it to repeat.
- **Tremvelo**: Standard and harmonic tremolo, stereo Lane, and a choice of straight, swinging, or lurching timing.
- **Ayahuasca**: Stereo tremolo and fuzz. Smooth swells or hard Chop, with pulsing volume and color.
- **Room**: Warm room reverb with Close and Room mic positions, wet-only low cut, and Off, 20 ms, or 40 ms pre-delay.

## Rebuilt engines

- **Bark**: Five electric pianos, now featuring the Rhodes Mk V. New voicing, mallet sounds, amp rigs, and presets. Hold Shift and click Blue to select the previous model. Back up existing sounds and the older pack before updating; some saved sounds may sound different.
- **Fret**: Revoiced electric bass with a Lake Green bass illustration. New factory presets and updated pickup, mute, and amp sounds. Fliptop replaces Tube.

## Effect updates

- **Pong**: Tape is the default. In milliseconds mode, move Table for pitch swoops or hold Shift for fine timing. Choose Tape, Worn, Hardcourt, or Foam. Doubles sends later repeats across the table; Comp has its own graphic.
- **Orbit**: High Space widens the chorus into the midrange without as much metallic edge. Dry audio is unchanged.
- **Cube**: Material and Vocal move from ringing surfaces to vowel-like sweeps. Updated mode popups.
- **Skatter**: Capture a lingering layer in Afterimage. Gray click consistently uses Playback.
- **Syrup**: Drive reads 00–99 and has a wider upper range. More efficient stereo processing preserves the same sound as the previous trial.
- **Squash**: In Pump Free, Shift and Blue click select a faster recovery that brings the beat back sooner.

## Install and rollback

See the [install instructions](README.md#install) and the [3.0 Quick Reference](docs/Midnight94-3.0-Quick-Reference.pdf). The four new catalog entries become visible after Open-Field merges their PR. The current compatible base is 53; do not replace base or firmware as part of this update.

[Previous stable files](https://github.com/midnightops94/open-field-midnight94/tree/4f1bc926c0b9c0b1f7658d29f68dc0001b4659ee) remain available. Orbit 25 passed emulator checks in both effect slots, not a physical Field test.

## Earlier release notes

## Pong 24

- Get a tape-style pitch sweep when turning Table in Tape + MS.
- Turn Table for smaller time steps, or hold Shift for finer control. Sync divisions are unchanged.
- Try Tape Bounce and Comp Players. Max Rally and Input hold the loop.

Pong 24 is the approved Field trial. This release does not claim that Open-Field can never disable the effect under a heavy load.

# Approved device updates

These pack updates are individual downloads; the 2.0 install ZIP remains the original snapshot.

Organ 8: the owner reported a good Field test. Separate instruction-model stress exceeded the 40,000-cycle per-voice declaration under simultaneous control changes; full polyphony with tape and effects was not established.

## Bark 17

- Balance electric piano family levels.
- Preserve more center sound at high Wag.

## Fret 16

- Tighten upper palm damping and smooth active-note retriggers.
- Pickup label leaves room for the click cue.

## Plonk 12

- Shape Strike decay across a wider useful range.
- Add Warm Mallet and Odd Resonator factory sounds.

## Organ 8

- Refine Drive blending and the stereo cabinet.
- Smooth low-level crossover behavior.

## Virus 12

- Tame the hottest Drive settings.
- Smooth held-note mode changes.

## Wave 25

- Remember the selected bank for each sound slot.

## Cube 10

- Add body at intermediate Mix.
- Refine high Resonance and Voice Morph.

## Orbit 11

- Improve bass focus at wide Space.
- Hold Shift and click blue for fine Speed.

## Skatter 12

- Keep more rhythm at low Scatter.
- Smooth capture release.

## Split 10

- Reduce insertion gain at typical settings.
- Make Fold build later in its range.

## Squash 11

- Refine Cushion and detector timing.
- In Pump, Shift-click gray for Free or Tempo release.

## Syrup 14

- Give low and mid cutoff more travel.
- Refine driven resonance and wet headroom.

# Midnight94 2.0 release notes

- **Optic 19** shows the shorter **C5 Grand** title in the picker and on the instrument screen. Saved selections and the starter SFZ/WAV keep the same filenames. The sampled instruments use their original sample rates on disk and the internal sample playback runs at 44.1 kHz, with output at the 88.2 kHz host rate.
- **Wave 23** keeps factory presets on the eight built-in banks. The picker shows where optional tables are stored, and longer titles fit inside their lanes. The Shift page uses outlined tabs and hides the unassigned Twin controls while held.
- **Orbit 9** has a matching Mod Shape popup and outlined Shift labels. Shift hides Drift’s label and value. Shift + ochre still fine-adjusts Drift.
- **Pong 18** adds longer repeats at the top of Rally and Input. Lower Rally to return to the usual decay. Bring Input down to stop feeding new sound while the existing tail plays out.
- **Virus** uses outlined Shift tabs and a stock-style oscillator choice popup. The instruments and effects with encoder options use selected-choice glyphs and popup feedback where appropriate.

The exact 16-pack set passed static N2 placement and required import checks against Open-Field 0.35/base 53. The release source reproduces the shipped pack bytes. Host tests matched Optic 19 audio, including layered notes and chord tails, to Optic 18. The physical observation for the compact C5 load applies to the same sample pair. A native cold boot of this exact full set and physical timing of a sustained full chain remain open.
