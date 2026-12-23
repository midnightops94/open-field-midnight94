# Build and verify

The 4.0 packs are distributed as checksum-verified artifacts. The source trees and rebuild commands below describe older release snapshots; do not use them to claim byte-for-byte reproduction of the 4.0 updates. See MANIFEST.json for exact current pack identities and README.md for the recommended install base. The original install archives are historical snapshots.

# Build the release packs

## December 11 engine level update

The eight updated engine binaries and exact SHA-256 hashes are listed in MANIFEST.json. The historical build commands below refer to their respective older source snapshots and do not reproduce this level update.

Use the public [Open-Field SDK](https://github.com/LaP0573/open-field) checkouts at `25a8d7f524ec3f46902cbd8a96779df32fa5e9bc` (SDK 20 tooling) and `7470afbcd4f92d82f35278812d1f2b0b89c2a581` (SDK 49 tooling), together with the Open-XY toolchain integration at `f10f6bdc397b2766bb02ee68041687fcc478bdd1`. Set up the Blackfin toolchain as described in the [public build guide](https://github.com/LaP0573/open-field/blob/7470afbcd4f92d82f35278812d1f2b0b89c2a581/docs/build.md). These SDK revisions are build inputs. The released install target is Open-Field 0.35/base 53, revision `25caaab406da7d3ea96a781cd769f8badddcbb86`.

The reference Linux BF707 `bfin-elf-g++` reports 8.0.0 20171013 and SHA-256 `28a1009c58cb99cdb3c58a0f455818831bfc39ac3b79acdabc62a9eae9cff47d`. Set `SDK20`, `SDK49` and an empty `OUT` to absolute paths and add the toolchain `bin` folder to `PATH`. From the repository root, run:

```sh
python3 source/build-approved.py "$OUT/candidates"
for device in bark fret plonk organ virus wave cube orbit skatter split squash syrup; do
  cmp "$OUT/candidates/$device.pack" "packs/$device.pack"
done
# The original commands still build stable Ampig 17 and SID 11; the
# Pong command below now builds Pong 24. Optic 21 is separately catalog-pinned;
# the commands below are retained for that historical snapshot.
python3 source/main/extra/ampig/build.py "$SDK20" "$SDK20/open-xy/local/toolchain" "$OUT/preserved"
sh source/main/src/sid/build.sh "$SDK20" "$OUT/preserved/sid.pack"
sh source/pong/build.sh "$SDK20" "$OUT/preserved/pong.pack"
```

Check release assets from the repository root with `sha256sum -c SHA256SUMS`. The original 2.0 install archive has its own checksum list; it is a historical snapshot.

## Exact Pong 24 pack

```sh
sh source/pong/build.sh "$SDK20" "$OUT/pong.pack"
cmp "$OUT/pong.pack" "packs/pong.pack"
```
