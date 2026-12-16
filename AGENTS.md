# vendor/decomp

Rules for agents that edit this submodule.

## Pure decomp

Write game C++ and headers only.
Keep port `#if`, `NSMBU_*` macros, harness includes, and guest-memory shims out of this tree.
Put verify and decomp-build glue under the parent repo's `tools/verify/` and `tools/decomp_build/`.

Leave this tree uncommitted for human review.
Commit inside this submodule only when the user asks.

## Track every sketch, declare, and decompile

When you sketch, declare, or decompile a function in this tree, update both files before you finish:

1. [CHANGELOG.md](CHANGELOG.md): one bullet under today's `## YYYY-MM-DD` (newest first).
   Use `### Sketched` for a pseudocode stub, `### Declared` for a declaration-only change, or `### Decompiled` when a verified body landed.
   Name the symbol and the address when useful.
2. [docs/progress.md](docs/progress.md): refresh counts, focus, and the recently-landed line so they match the tree.

A **sketch** is a declaration plus a body that is only a `/* Sketch: ... */` pseudocode comment.
It is not verified.
A later decompile replaces that comment with real C++.

For port-added symbols (not from aboood40091 or an nsmbu org sync), also update [docs/port-added-functions.md](docs/port-added-functions.md).

Done when the source change and those tracking files agree.
Do not finish with only the C++ change.

## Docs map

| File | Role |
| --- | --- |
| [CHANGELOG.md](CHANGELOG.md) | Dated log of each declare / decompile |
| [docs/progress.md](docs/progress.md) | Living counts and focus for port-added work |
| [docs/port-added-functions.md](docs/port-added-functions.md) | Full port-added symbol inventory |

Player-facing port notes stay in the parent `CHANGELOG.md`.
