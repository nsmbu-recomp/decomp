# Port decomp progress

Living summary of game functions added in this tree for the nsmbu-recomp port.
This page is not the AboodXD / nsmbu-org inventory.

Update this file whenever you declare or decompile a port-added function.
Also append [CHANGELOG.md](../CHANGELOG.md) under today's date.
The full symbol list is [port-added-functions.md](port-added-functions.md).

Addresses are USA v1.3.0.

## Counts

Recount from [port-added-functions.md](port-added-functions.md) when that list changes.

| Area | Decompiled | Declared only |
| --- | ---: | ---: |
| CourseInfo | 17 | 0 |
| FieldGame / FieldPlayerData / InfoStats | 14 | 0 |
| CourseTask | 3 | 0 |
| AreaTask | 2 | 0 |
| Scene / MainGame / SaveMgr / ResMgr | 13 | 0 |
| Boss demo (FinalKoopa path) | 5 | 12 |
| PlayerPosTable / PlayerMgr helpers | 0 | 8 |
| State dispatch (layout notes) | 0 | 3 (documented) |
| **Total (excl. state notes)** | **54** | **20** |

## Focus

Current port work includes level hot-reload ownership (`CourseTask` / `AreaTask` ctor and dtor) and the finale Bowser demo path.

- `CourseTask` and `AreaTask` construct/destroy in-object state only.
  Pack load stays in `CourseTask::prepare` and `ResMgr::loadCourseResPack`.
- Ready / execute stubs exist for `BossDemo` and `FinalKoopaDemo`.
- `Prof_24A::create` and `PlayerPosTable::registerPlayer_` are sketched; remaining PlayerPosTable helpers stay declared only.
- BattleStDemo / BattleEdDemo bodies for `FinalKoopaDemo` stay declared only (skipped as low-value / poorly mapped for sketch).

Course load is already decompiled.
FieldGame checkpoint and coin helpers are already decompiled.
`CourseTask::prepare` and the Scene / SaveMgr bodies for that path are already decompiled.

## Recently landed

- `CourseTask::CourseTask` / `~CourseTask` (`0x024BCAA0` / `0x024BC950`) and `AreaTask::AreaTask` / `~AreaTask` (`0x024B5398` / `0x024B5254`) written for hot-reload ownership.
  Harness blocked (sead task vtables; AreaTask mem/vptr).
  Both sources stay in parent `drop.txt`.
- `SaveMgr.cpp` left parent `drop.txt` (2026-12-17).
  Verified slots cover `sanitizeRecord` / `writeDefaultPlayerCharacterTables` and related complete bodies.
  All cpp sketches (SaveMgr personal/CRC, PlayerPosTable, Prof_24A, FinalKoopa*) stay under `#if 0` until verified.
- `Prof_24A::create` (`0x029DC7E4`) sketched: zone actor alloc, scroll AABB from spawn nybbles, Location register on course data, `mIsActive`.
- `PlayerPosTable::registerPlayer_` (`0x028F2188`) sketched: per-slot player / pos / speed pointers; mask bit set in `PlayerMgr::setPlayer`.
- `crc32OverBytes` (`0x029F19C4`) sketched: lazy CRC-32 table (`0xEDB88320`) plus byte loop for trailer helpers.
- `recomputeCrcTrailer` (`0x029E2994`) sketched: CRC32 of `block[0 .. size-4)` via `0x029F19C4`, big-endian u32 trailer stored at `block + size - 4`; `writePersonalSavedata` and full save writes.
- `verifyCrcTrailer` (`0x029E2924`) sketched: CRC32 of `block[0 .. size-4)` vs big-endian trailer at `block + size - 4` (`0x029F19C4`); personal save and `SaveData` block loads.
- `checkFinalKoopaDemoStoryGate_` (`0x0290FFA8`) sketched: phase dispatch `0`–`4`; phase `1` BattleStDemo applies `0x1023A8EC` sub-index `0` via `sub_0290C688` with no extra gates; phases `3`/`4` require player land + state predicate and advance `demo+0x34`.
- `Prof_24A::getCourseProgressGate_` (`0x029DCF3C`) sketched: MainGame `+0x21DFA` save marker — `1` if unset, `2` if already visited (finale map-event progress gate).
- `FinalKoopaDemo::checkAllPlayersAtDemoWalkTargets_` (`0x020920A8`) sketched: four `PlayerMgr` actor slots; `mPos.x` vs per-slot `+0x181c` walk targets and `0x10016A6C` epsilon; demo-type gate @ `0x0291892C`; not the Ready scroll-line `PlayerPosTable` helper.
- `FinalKoopaDemo::findFinalKoopaBossForDemo_` (`0x02092FA0`) sketched: `ActorMgr::find` profile 374; lazy find cookie @ `0x101FA058`/`0x101FA078`; vtbl `+0xC` alive gate; not used on Ready → BattleStDemo (`bossSearch` / 725).
- `FinalKoopaDemo::checkBattleStDemo` (`0x020944B4`) sketched: unconditional true so Ready always passes the BattleStDemo vtbl gate for finale demo.
- `FinalKoopaDemo::checkPlayerCrossedDemoScrollLine_` (`0x02093EBC`) sketched: four-slot `PlayerPosTable::mPosPtr` walk; true when any slot X ≥ `mDemoScrollX - 48` (position pointers, no null check).
- `FinalKoopaDemo::initialize` (`0x02093FB8`) sketched: `mDemoScrollX = BgScrollMgr scroll limit @ +0xD0 + 176` for finale walk-in / Ready scroll gate.
- `FinalKoopaDemo::bossSearch` / `FinalKoopaJr::findForDemo_` (`0x02093F20`) sketched: `ActorMgr::find` profile 725; `Actor` vtbl `+0xC` alive gate; same code as Jr static (Ready boss slot is Jr, not FinalKoopa 374).
- `SaveMgr::writePersonalSavedata` (`0x029D9CBC`) sketched: state-6 save of 8-byte `mPersonalSavedata` to `save_act://rp_personal_savedata.dat` with CRC recompute and write-error handling.
- `SaveMgr::readPersonalSavedata` (`0x029D9AD8`) sketched: state-5 load of `save_act://rp_personal_savedata.dat` into `mPersonalSavedata` with CRC check and version normalize.
- `SaveMgr::startWritePersonalSavedata` (`0x029D8394`) sketched: state-6 kicker for `save_act://rp_personal_savedata.dat` when `mStatus` is ready.
- `SaveMgr::startReadPersonalSavedata` kicks delegate-thread state `5` for `save_act://rp_personal_savedata.dat`.
- `SaveMgr::clearPersonalSavedata` zeros the personal-save buffer via `OSBlockSet`.
- `SaveMgr::normalizePersonalSavedataVersion` clamps loaded personal-save version to `2`.
- `SaveMgr::setPersonalSavedataVersion` decompiled with `PersonalSavedata` (8-byte version + CRC layout).

## Historical note

`sub_0299477C` (`0x0299477C`) was decompiled then removed.
`Scene::setNextScene` still reaches that address through `decomp::call`.
