# Credits and sample terms

Midnight94 authored the pack code, preset settings, device artwork, all eight Wave factory wavetable banks and the eight companion Wave WAVs. The Wave banks are original synthesized tables. See the [midnight94 Pack License](LICENSE).

Optic’s Bright Rim art and baked Choir PCM come from the original Optic V6 audition contributors under the [Optic MIT license](LICENSES/Optic-MIT.txt). Virus is an original synth. The packs call Open-Field’s documented runtime APIs and rely on the installed text renderer, with the [Open-Field MIT notice](LICENSES/Open-Field-MIT.txt) retained for SDK-derived material.

| Optic title | Credit and terms | Changes for Optic |
| --- | --- | --- |
| C5 Grand | Yamaha C5 recorded by Alexander Holm for Salamander Grand Piano V3. SFZ remapping by kinwie. [Source](https://sfzinstruments.github.io/pianos/salamander/) · [CC BY 3.0](LICENSES/Salamander-CC-BY-3.0.txt) | Two recorded velocity layers, edited tails and stereo 32 kHz PCM16, consolidated into one pool using SFZ frame offsets. |
| Felt Upright | Fuchs & Möhr felt upright recorded by Tom Guder, who dedicated the original WAVs to the public domain. [Creator’s announcement](https://www.polyphone.io/en/forum/your-creations/850-acoustic-felt-piano-upright-fuchs-mohr) · [Sample mirror](https://huggingface.co/datasets/cueharbor/starter-instruments/tree/0b2c26e132a14c4e593201b4e6705483f7d1eb89/felt-piano) | Twelve sampled roots, three recorded dynamics, stereo 48 kHz PCM16. The longest tails were shortened with a terminal fade. |
| Spanish Nylon | Spanish classical guitar sampled by Roberto for FreePats. [Source](https://freepats.zenvoid.org/Guitar/acoustic-guitar.html) · [CC0 1.0](LICENSES/Spanish-Guitar-CC0.txt) | Adapted key ranges and mapping, including reuse of low E for pitches below it. Consolidated the existing mono PCM16 samples into one pool. |
| Wurlitzer EP200 | Greg Sullivan’s Wurlitzer EP200 v1.1, mapped to SFZ by kinwie. [Source](https://github.com/sfzinstruments/GregSullivan.E-Pianos) · [CC BY 3.0](LICENSES/Wurlitzer-CC-BY-3.0.txt) | Two velocity layers, map tuning applied during PCM16 preparation, and one offset-addressed mono WAV. |

Pooling the starter WAVs changed their storage layout. The same region PCM, playback boundaries and velocity maps were checked against the previous prepared Optic instruments. Each pair’s exact hashes are in [MANIFEST.json](MANIFEST.json).
