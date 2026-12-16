# Decomp changelog

What changed in the NSMBU game decomp under this tree.
This file is for decomp writers and the port that vendors this submodule.
It is not the player-facing port `CHANGELOG.md`.

Leave decomp source and this file uncommitted for human review.
Commit inside this tree only when someone asks.
Agent rules are in [AGENTS.md](AGENTS.md).

Headings are dates only (`## YYYY-MM-DD`), newest first.
There are no version numbers.
Track **each** sketched, declared, or decompiled piece as its own bullet under today's date.
Use `### Sketched` for a pseudocode stub, `### Declared` for a declaration-only change, and `### Decompiled` when a verified body landed.
Name the symbol, and the address when useful.
When today's heading is missing, add it at the top.
Also refresh [docs/progress.md](docs/progress.md) on the same change.

## 2026-12-16

### Decompiled

- **SaveMgr::startReadPersonalSavedata** (`0x029D82D4`). When idle, sets reading status and posts delegate-thread message `5` to load personal save data.

- **SaveMgr::clearPersonalSavedata** (`0x029D6F54`). Zeros the 8-byte `mPersonalSavedata` buffer through `OSBlockSet`.

- **SaveMgr::normalizePersonalSavedataVersion** (`0x029D9ABC`). Clamps the personal-save version byte to at most `2` after a successful load.

- **SaveMgr::setPersonalSavedataVersion** (`0x029D8264`). Stores the personal-save version byte in `mPersonalSavedata`; adds the 8-byte `PersonalSavedata` layout beside `SaveData`.

### Declared

- **FinalKoopaDemo Ready and execute.**
  Headers and stub sources for `FinalKoopaDemo` and `BossDemo`, including Ready-state gates, `executeState_Ready`, and `execute` entry points.

- **Finale arena helpers.**
  `FinalKoopa`, `FinalKoopaJr`, `FinalKoopaStoryGate`, and `Prof_24A` course-event zone declarations used by the demo scroll and intro path.

- **PlayerPosTable.**
  Table and pointer semantics for demo scroll X reads at `0x101E1E14`, beside `PlayerMgr` and `BgScrollMgr` notes on the scroll gate versus walk targets.

- **StateMethod null return.**
  Notes that `executeStateMethod` returns when `mState` is null, and clarifies the actor `+0x17B0` layout used by demo state dispatch.
