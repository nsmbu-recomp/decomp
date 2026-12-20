# decomp

Rules for agents that edit this submodule.

## Pure decomp

Write game C++ and headers only.
Keep port `#if`, `NSMBU_*` macros, harness includes, and guest-memory shims out of this tree.
Put verify and decomp-build glue under the parent repo's `tools/verify/` and `tools/decomp_build/`.

Leave this tree uncommitted for human review.
Commit inside this submodule only when the user asks.

## Guest helpers (`decomp::`) — last resort

Prefer typed members and ordinary C++ calls: `mStatus`, `mPersonalSavedata->version`, `info->isTitle()`, `thread->sendMessage(...)`.

Use `decomp::be32`, `decomp::be16`, `decomp::bef32`, `decomp::call`, `decomp::guest_gpr`, `decomp::set_guest_gpr`, and `decomp::arg_u32` only when a readable form cannot pass `tools/verify` yet.

Typical forced cases today:

- Word or pointer fields through a guest `this` (host endian would misread the RPX bytes).
- Callees that exist only by guest address, or that must show up in the harness call trace as `decomp::call(0x…)`.
- Imports such as `OSBlockSet` reached by import address.

Do not reach for these helpers first.
Write the readable body (or a sketch) first.
Introduce a `decomp::` op only after verify fails without it, and keep the span as small as possible.

Same-file helpers that look replaceable (`decomp::call(0xADDR, …)` where `ADDR` is already a body in this tree) often still need the address call: the plain recompile records that nested call, and a direct C++ call does not.
A file that ends with `/* NSMBU glue` can keep the readable `sub_XXXXXXXX` call.
Parent `tools/verify/autoglue.py` rewrites that call to `decomp::call` in the build directory.
See parent `tools/verify/README.md`.

## Track every sketch, declare, and decompile

When you sketch, declare, or decompile a function in this tree, update both files before you finish:

1. [CHANGELOG.md](CHANGELOG.md): one bullet under today's `## YYYY-MM-DD` (newest first).
   Use `### Sketched` for a pseudocode stub, `### Declared` for a declaration-only change, or `### Decompiled` when a verified body landed.
   Name the symbol and the address when useful.
2. [docs/progress.md](docs/progress.md): refresh counts, focus, and the recently-landed line so they match the tree.

A **sketch** is a declaration plus a body that is only a `/* Sketch: ... */` comment of readable C-like pseudocode (named fields, calls, branches, and behavior).
It is not verified.
A later decompile replaces that comment with real C++.

Wrap every sketch (`// Address:` and the function) in `#if 0 // not a decomp slot until verified` … `#endif`.
Leave the sketch in the file; do not delete it.
Parent `gen.py` skips `#if 0` so the sketch does not become a decomp slot.
Remove the `#if 0` when a verified body replaces the sketch.

Write sketches in that C-like form only.
Never paste PowerPC (or other) assembly into sketches, changelog notes, progress lines, source or header comments, or developer-doc sketches: no mnemonics (`lwz`, `lfs`, `blr`, …), register names (`r3`, `f0`, …), or instruction listings.
Game binary disassembly is copyrighted; putting it in the tree is illegal distribution.
Keep addresses and symbol names; describe loads and stores in prose or C-like pseudocode (`mStatus = Writing`, `pos->x >= threshold`).

For port-added symbols (not from aboood40091 or an nsmbu org sync), also update [docs/port-added-functions.md](docs/port-added-functions.md).

Done when the source change and those tracking files agree.
Do not finish with only the C++ change.

## Docs map

| File | Role |
| --- | --- |
| [CHANGELOG.md](CHANGELOG.md) | Dated log of each declare / decompile |
| [docs/progress.md](docs/progress.md) | Living counts and focus for port-added work |
| [docs/port-added-functions.md](docs/port-added-functions.md) | Full port-added symbol inventory |
| [docs/verify-progress.md](docs/verify-progress.md) | Which written bodies pass parent `tools/verify` |

Player-facing port notes stay in the parent `CHANGELOG.md`.
