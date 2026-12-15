# REDPRO2
Decompilation of New Super Mario Bros. U v1.3.0 US.  
The scope of this project is unclear.
Initially, it was just the decompilation of the graphics system in NSMBU.
However, I found myself decompiling more from NSMBU as needed for research and documentation purposes.
Maybe this will reach 100% in 50 years :D.  
See Sead for matching policy.  

## Dependencies
Reverse-engineered game headers live in `include/` in this repository (formerly [nsmbu/headers](https://github.com/nsmbu/headers)).

NintendoWare and engine dependencies are git submodules under `lib/`.

* [sead](https://github.com/nsmbu/sead) is `lib/sead`.
  It includes the packages agl and nw_ptcl.
  Its Eft add-in is a nested submodule at `packages/nw_ptcl/library/addins/Eft` (same tree as `lib/Eft`).
* [FFL](https://github.com/nsmbu/FFL) is `lib/ffl`.
  Its ninTexUtils tool is a nested submodule.
* [G3d](https://github.com/nsmbu/G3d), [Lyt](https://github.com/nsmbu/Lyt), [Snd](https://github.com/nsmbu/Snd), [Sys](https://github.com/nsmbu/Sys), and [Eft](https://github.com/nsmbu/Eft) are the NintendoWare libraries used by the decomp build.

Run `git submodule update --init --recursive` from this directory before a decomp build.