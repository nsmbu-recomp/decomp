# REDPRO2

Decompilation of New Super Mario Bros. U v1.3.0 US.
The scope of this project is unclear.
Initially, it was just the decompilation of the graphics system in NSMBU.
However, I found myself decompiling more from NSMBU as needed for research and documentation purposes.
Maybe this will reach 100% in 50 years :D.
See Sead for matching policy.

## Dependencies

Reverse-engineered game headers live in `include/` in this repository (formerly [nsmbu/headers](https://github.com/nsmbu/headers)).

NintendoWare and engine dependencies are vendored under `lib/` (no nested git submodules).
Upstream remotes and the pull workflow are documented in the nsmbu-recomp `decomp-sync` skill (`tools/decomp/sources.toml`, `tools/decomp/sync_upstream.py`).

* [sead](https://github.com/nsmbu/sead) is `lib/sead`.
  It includes the packages agl and nw_ptcl.
  Its Eft add-in is a copy of `lib/Eft` at `packages/nw_ptcl/library/addins/Eft`.
* [FFL](https://github.com/nsmbu/FFL) is `lib/ffl`.
  Its [ninTexUtils](https://github.com/aboood40091/ninTexUtils) tool is vendored at `tools/ninTexUtils`.
* [G3d](https://github.com/nsmbu/G3d), [Lyt](https://github.com/nsmbu/Lyt), [Snd](https://github.com/nsmbu/Snd), [Sys](https://github.com/nsmbu/Sys), and [Eft](https://github.com/nsmbu/Eft) are the NintendoWare libraries used by the decomp build.

Progress notes live in [CHANGELOG.md](CHANGELOG.md) under dated headings (`## YYYY-MM-DD`, newest first).
Track each declared or decompiled piece there for human review.
Leave local decomp edits uncommitted until someone asks to commit on **master**.
Player-facing port notes stay in the parent repo's `CHANGELOG.md`.

Clone or update this tree through the parent repo's `vendor/decomp` submodule (branch **master**).
From the port root, run:

```bash
git submodule update --init vendor/decomp
git -C vendor/decomp checkout master
git -C vendor/decomp pull --ff-only
```