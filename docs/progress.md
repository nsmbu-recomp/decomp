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
| CourseTask | 1 | 0 |
| Scene / MainGame / SaveMgr / ResMgr | 13 | 0 |
| Boss demo (FinalKoopa path) | 5 | 19 |
| PlayerPosTable / PlayerMgr helpers | 0 | 9 |
| State dispatch (layout notes) | 0 | 3 (documented) |
| **Total (excl. state notes)** | **50** | **28** |

## Focus

Current port work centers on the finale Bowser demo path.

- Ready / execute stubs exist for `BossDemo` and `FinalKoopaDemo`.
- Scroll-gate helpers (`PlayerPosTable`, `Prof_24A`, story gate) are declared only.
- BattleStDemo / BattleEdDemo bodies for `FinalKoopaDemo` are still declared only.

Course load is already decompiled.
FieldGame checkpoint and coin helpers are already decompiled.
`CourseTask::prepare` and the Scene / SaveMgr bodies for that path are already decompiled.

## Recently landed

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
