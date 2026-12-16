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
| Boss demo (FinalKoopa path) | 5 | 20 |
| PlayerPosTable / PlayerMgr helpers | 0 | 9 |
| State dispatch (layout notes) | 0 | 3 (documented) |
| **Total (excl. state notes)** | **50** | **29** |

## Focus

Current port work centers on the finale Bowser demo path.

- Ready / execute stubs exist for `BossDemo` and `FinalKoopaDemo`.
- Scroll-gate helpers (`PlayerPosTable`, `Prof_24A`, story gate) are declared only.
- BattleStDemo / BattleEdDemo bodies for `FinalKoopaDemo` are still declared only.

Course load is already decompiled.
FieldGame checkpoint and coin helpers are already decompiled.
`CourseTask::prepare` and the Scene / SaveMgr bodies for that path are already decompiled.

## Recently landed

- `SaveMgr::startReadPersonalSavedata` kicks delegate-thread state `5` for `save_act://rp_personal_savedata.dat`.
- `SaveMgr::clearPersonalSavedata` zeros the personal-save buffer via `OSBlockSet`.
- `SaveMgr::normalizePersonalSavedataVersion` clamps loaded personal-save version to `2`.
- `SaveMgr::setPersonalSavedataVersion` decompiled with `PersonalSavedata` (8-byte version + CRC layout).

## Historical note

`sub_0299477C` (`0x0299477C`) was decompiled then removed.
`Scene::setNextScene` still reaches that address through `decomp::call`.
