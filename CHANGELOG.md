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

## 2026-12-17

### Decompiled

- **CourseTask::CourseTask** (`0x024BCAA0`) and **CourseTask::~CourseTask** (`0x024BC950`).
  In-object setup and teardown for the `0x5A4` task blob (layout slots, `FieldGameData`, string bands, delegate node).
  Does not load packs.
  Pack load stays in `prepare`.
  Harness blocked on host `sead::TaskBase` / `CalculateTask` vtables.
- **AreaTask::AreaTask** (`0x024B5398`) and **AreaTask::~AreaTask** (`0x024B5254`).
  Controller storage at `+0xCC`, eleven pad lanes, bound box, and singleton disposer.
  Does not own `course_res_pack` archives.
  Harness blocked on nested guest memset mocks (ctor) and destructor vptr dispatch (dtor).

### Declared

- **SaveMgr** personal-save and CRC sketches (`readPersonalSavedata` `0x029D9AD8`, `startWritePersonalSavedata` `0x029D8394`, `writePersonalSavedata` `0x029D9CBC`, `crc32OverBytes` `0x029F19C4`, `verifyCrcTrailer` `0x029E2924`, `recomputeCrcTrailer` `0x029E2994`).
  Kept in place under `#if 0 // not a decomp slot until verified` so `gen.py` does not emit slots.
  Header declarations stay.
  Verified SaveMgr bodies remain live in `SaveMgr.cpp`.

- Same `#if 0` wrap for other cpp sketches: `PlayerPosTable::registerPlayer_`, `Prof_24A::{create,getCourseProgressGate_}`, `checkFinalKoopaDemoStoryGate_`, and the six `FinalKoopaDemo` sketch helpers.
  Live `FinalKoopaDemo` Ready/execute bodies stay outside `#if 0`.
  Parent dropped that source from `tools/decomp_build/drop.txt`.

## 2026-12-16

### Decompiled

- **CourseInfo** tail helpers (`0x024D3888`, `0x024D38B4`, `0x024D3928`, `0x024D3940`).
  Readable same-file `sub_*` calls.
  Parent `tools/verify/autoglue.py` rewrites them to `decomp::call` under an `/* NSMBU glue` block.
  Verify still `100/100 ok`.

### Sketched

- **Prof_24A::create** (`0x029DC7E4`). Allocates the 0x50-byte zone actor, builds a scroll-trigger AABB from spawn nybbles, registers a course Location packet (`0x029A7558` / `0x029A65E8`), sets `mIsActive`.

- **PlayerPosTable::registerPlayer_** (`0x028F2188`). Stores `PlayerObject*`, `&mPos`, and speed ptr (`actor+0x78`) for `player_no` in `[0,4)`; `mActiveMask` is set by `PlayerMgr::setPlayer` before the tail call.

- **crc32OverBytes** (`0x029F19C4`). Lazy IEEE CRC-32 table (`0xEDB88320`) then byte loop; used by `verifyCrcTrailer` / `recomputeCrcTrailer`.

- **recomputeCrcTrailer** (`0x029E2994`). Companion to `verifyCrcTrailer`: CRC32 of the first `size - 4` bytes via `0x029F19C4`, written as a big-endian u32 trailer at `block + size - 4`; used by `writePersonalSavedata` and full save writes.

- **verifyCrcTrailer** (`0x029E2924`). `SaveData`-style block check: CRC32 of the first `size - 4` bytes via `0x029F19C4`, compared to the big-endian u32 trailer at `block + size - 4`; used by `readPersonalSavedata` and full save loads.

- **checkFinalKoopaDemoStoryGate_** (`0x0290FFA8`). Phases `0`–`2`: `sub_0290C688` story-state apply (`0x1023A8CC` vs `0x1023A8EC`, sub-index `0`/`1`) then true; phase `1` is the BattleStDemo battle-start path (apply only). Phase `3`: all active players `isBossDemoLand`, `sub_0290CBAC` state predicate, `demo+0x34` must be `3` → `4`. Phase `4`: predicate only, `+0x34` `5` → `6`. Else false.

- **Prof_24A::getCourseProgressGate_** (`0x029DCF3C`). Reads MainGame save byte @ `+0x21DFA`; returns `1` when zero (first visit), else `2`.

- **FinalKoopaDemo::checkAllPlayersAtDemoWalkTargets_** (`0x020920A8`). Four `PlayerMgr::mPlayerObject` slots (null / inactive skip via `0x0291892C`); refreshes `setControlDemoWalk` toward `this+0x181c` targets; true when every gated player has `mPos.x` within `0x10016A6C` of target and low bit set at `player+0x1acc` (contrast scroll-line `PlayerPosTable` test @ `0x02093EBC`).

- **FinalKoopaDemo::findFinalKoopaBossForDemo_** (`0x02092FA0`). `ActorMgr::find` profile 374 (`cProfileID_FinalKoopa`); lazy `ActorFindFunc` init @ `0x101FA058`/`0x101FA078` → `0x100069B0`; same `Actor` vtbl `+0xC` alive gate as `bossSearch` — not on the Ready → BattleStDemo vtable path (that uses Jr 725).

- **FinalKoopaDemo::checkBattleStDemo** (`0x020944B4`). Vtbl `+0x204`: always returns true; no base `BossDemo` battle-start predicate on the finale demo path.

- **FinalKoopaDemo::checkPlayerCrossedDemoScrollLine_** (`0x02093EBC`). Ready gate: compares each of four `PlayerPosTable::mPosPtr` slot X values against `mDemoScrollX - 48`; returns true on first slot with X ≥ threshold; no null skip on pointers.

- **FinalKoopaDemo::initialize** (`0x02093FB8`). Seeds `mDemoScrollX` from `BgScrollMgr` field `+0xD0` plus `FinalKoopaDemo_cDemoScrollXBias` (176); no base `BossDemo::initialize` call.

- **FinalKoopaDemo::bossSearch** / **FinalKoopaJr::findForDemo_** (`0x02093F20`). `ActorMgr::find` profile 725 (`cProfileID_FinalKoopaJr`); lazy `ActorFindFunc` init @ `0x101F9CBC`/`0x101F9CC0`; clears hit unless `Actor` vtbl `+0xC` returns true — shared with Jr static, not `findFinalKoopaBossForDemo_` (374).

- **SaveMgr::writePersonalSavedata** (`0x029D9CBC`). Delegate-thread state `6` body: recompute CRC on `mPersonalSavedata`, open `save_act://rp_personal_savedata.dat` for write, write 8 bytes, set `mWriteError`, finish and reset status.

- **SaveMgr::readPersonalSavedata** (`0x029D9AD8`). Delegate-thread state `5` body: open `save_act://rp_personal_savedata.dat`, read 8 bytes into `mPersonalSavedata`, verify CRC trailer, then normalize version.

- **SaveMgr::startWritePersonalSavedata** (`0x029D8394`). When idle, sets writing status and posts delegate-thread message `6` to save personal save data.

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
