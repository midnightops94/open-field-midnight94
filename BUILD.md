# Build the release packs

Use the public [Open-Field SDK](https://github.com/LaP0573/open-field) checkouts at `25a8d7f524ec3f46902cbd8a96779df32fa5e9bc` (SDK 20 tooling) and `7470afbcd4f92d82f35278812d1f2b0b89c2a581` (SDK 49 tooling), together with the Open-XY toolchain integration at `f10f6bdc397b2766bb02ee68041687fcc478bdd1`. Set up the Blackfin toolchain as described in the [public build guide](https://github.com/LaP0573/open-field/blob/7470afbcd4f92d82f35278812d1f2b0b89c2a581/docs/build.md). These SDK revisions are build inputs. The released install target is Open-Field 0.35/base 53, revision `25caaab406da7d3ea96a781cd769f8badddcbb86`.

The reference Linux BF707 `bfin-elf-g++` reports 8.0.0 20171013 and SHA-256 `28a1009c58cb99cdb3c58a0f455818831bfc39ac3b79acdabc62a9eae9cff47d`. Set `SDK20`, `SDK49` and an empty `OUT` to absolute paths and add the toolchain `bin` folder to `PATH`. From the repository root, run:

```sh
python3 source/main/tools/build_release.py --sdk20 "$SDK20" --sdk49 "$SDK49" \
  --out "$OUT/core" --compare "$PWD/packs" --device bark --device fret --device organ \
  --device plonk --device sid --device cube --device skatter --device split --device syrup
python3 source/main/tools/build_extra.py source/main "$OUT/extra" --sdk20 "$SDK20" \
  --sdk49 "$SDK49" --compare "$PWD/packs" ampig squash
python3 source/ui/tools/build_new.py orbit --sdk "$SDK49" --out "$OUT/orbit.pack"
sh source/ui/src/wave/build.sh "$SDK49" "$OUT/wave.pack"
python3 source/optic/tools/build_new.py optic --sdk "$SDK49" --out "$OUT/optic.pack"
python3 source/virus/tools/build_new.py virus --sdk "$SDK49" --out "$OUT/virus.pack"
sh source/pong/build.sh "$SDK20" "$OUT/pong.pack"
for device in orbit wave optic virus pong; do cmp "$OUT/$device.pack" "packs/$device.pack"; done
for device in ampig squash; do cmp "$OUT/extra/$device/$device.pack" "packs/$device.pack"; done
```

Check release assets from the repository root with `sha256sum -c SHA256SUMS`. The install archive has its own checksum list using the on-device paths.

## Exact Optic 30 pack

```sh
python3 source/optic/tools/build_new.py optic --sdk "$SDK49" --out "$OUT/optic.pack"
cmp "$OUT/optic.pack" "packs/optic.pack"
```
