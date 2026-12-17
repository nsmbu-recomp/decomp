# Port-added functions

Reference of NSMBU game functions declared or decompiled in this tree for the nsmbu-recomp port (IrishBruse).
Addresses are USA v1.3.0.

This list leaves out work from aboood40091 (`red-pro2` / AboodXD commits).
It also leaves out content pulled in from nsmbu org remotes (`headers`, `sead`, `FFL`, NintendoWare libs).
Dated progress bullets live in [CHANGELOG.md](../CHANGELOG.md).
Living counts and focus live in [progress.md](progress.md).

Status:

- **Decompiled**: a body exists under `src/`
- **Declared**: header (and optional stub) only; no matching decompiled body yet

## CourseInfo

| Symbol | Address | Status |
| --- | --- | --- |
| `CourseInfo::CourseInfo` | `0x024D281C` | Decompiled |
| `CourseInfo::reset` | `0x024D2904` | Decompiled |
| `CourseInfo::setNextWorldNo` | `0x024D293C` | Decompiled |
| `CourseInfo::setNextCourseNo` | `0x024D2954` | Decompiled |
| `CourseInfo::setNextFileNo` | `0x024D296C` | Decompiled |
| `CourseInfo::setNextNextGotoNo` | `0x024D2984` | Decompiled |
| `CourseInfo::setNextSceneEnterType` | `0x024D299C` | Decompiled |
| `CourseInfo::copyNextWorldNoAndCourseNo` | `0x024D29A4` | Decompiled |
| `CourseInfo::applyNextFileGotoFromCourseData` | `0x024D29B8` | Decompiled |
| `sub_024D384C` | `0x024D384C` | Decompiled |
| `CourseInfo::sub_024D3888` | `0x024D3888` | Decompiled |
| `sub_024D3890` | `0x024D3890` | Decompiled |
| `CourseInfo::sub_024D38B4` | `0x024D38B4` | Decompiled |
| `sub_024D3918` | `0x024D3918` | Decompiled |
| `CourseInfo::isStaffCredit` | `0x024D3928` | Decompiled |
| `sub_024D3930` | `0x024D3930` | Decompiled |
| `CourseInfo::isTitle` | `0x024D3940` | Decompiled |

Sources: `include/game_info/CourseInfo.h`, `src/game_info/CourseInfo.cpp`.

## CourseData / CourseDataFile

| Symbol | Address | Status |
| --- | --- | --- |
| `CourseData::loadRecordCourseFiles` | `0x0269A244` | Decompiled |
| `formatCoursePackName` | `0x0269A2B4` | Sketched |
| `CourseDataFile::loadCourseBin` | `0x02699AD4` | Decompiled |
| `CourseDataFile::parse` | `0x0269972C` | Decompiled |
| `CourseDataFile::getAreaData` | `0x02699D00` | Decompiled (verify deferred) |
| `CourseDataFile::findAreaIdForOverlappingBox_` | `0x02699D88` | Decompiled (verify deferred) |
| `CourseDataFile::getLocation` | `0x0269A020` | Decompiled |
| `CourseDataFile::getRailInfo` | `0x0269A0A8` | Decompiled |

Sources: `include/map/CourseData.h`, `src/map/CourseData.cpp`.

Needed for phase-2 level soft-reload: repoint `mBlock` / `mBlockSize` / `mBlockEntryNum` from a `courseN.bin` image without replacing the whole `CourseData` singleton.

## FieldGame / FieldPlayerData / InfoStats

| Symbol | Address | Status |
| --- | --- | --- |
| `sub_024BAC50` | `0x024BAC50` | Decompiled |
| `FieldGameData::clearCheckPoint` | `0x024BAD4C` | Decompiled |
| `FieldGameData::getCheckPointIndexIfMatches` | `0x024BADCC` | Decompiled |
| `FieldGameData::setCheckPoint` | `0x024BADF4` | Decompiled |
| `FieldGameData::FieldGameData` | `0x024C1B04` | Decompiled |
| `FieldGameData::sub_024C1DF0` | `0x024C1DF0` | Decompiled |
| `FieldGameData::sub_024C1E8C` | `0x024C1E8C` | Decompiled |
| `FieldGameData::sub_024C1F50` | `0x024C1F50` | Decompiled |
| `FieldGameData::sub_024C1FC4` | `0x024C1FC4` | Decompiled |
| `FieldGameData::setCoinNum` | `0x024C203C` | Decompiled |
| `FieldGameData::clearAllPlayerCoinNums` | `0x024C2044` | Decompiled |
| `FieldGameData::sub_024C2230` | `0x024C2230` | Decompiled |
| `sub_024C27B8` | `0x024C27B8` | Decompiled |
| `sub_024C41B4` | `0x024C41B4` | Decompiled |

Sources: `src/game/FieldGame.cpp`, `FieldPlayerData.cpp`, `InfoStats.cpp`.

## CourseTask

| Symbol | Address | Status |
| --- | --- | --- |
| `CourseTask::CourseTask` | `0x024BCAA0` | Decompiled |
| `CourseTask::~CourseTask` | `0x024BC950` | Decompiled |
| `CourseTask::prepare` | `0x024BD86C` | Decompiled |
| `registerCourseArchiveFile` | `0x024BD4F8` | Decompiled |

Source: `src/game/CourseTask.cpp` (handwritten structured bodies).
`registerCourseArchiveFile` is `src/game/CourseTaskRegisterCourseArchiveFile.cpp`.
Harness for ctor/dtor is blocked on sead task vtables.

## ActorCreateMgr

Level MapActor spawn manager (`ActorCreateMgr::sInstance` at `0x101C30C0`).

| Symbol | Address | Status |
| --- | --- | --- |
| `ActorCreateMgr::resetAreaEnterPartitionTable_` | `0x02004880` | Decompiled |
| `ActorCreateMgr::spawnDeferredWalkListHigh_` | `0x02005734` | Decompiled (verify deferred) |
| `ActorCreateMgr::spawnDeferredWalkListMid_` | `0x0200550C` | Decompiled (verify deferred) |
| `ActorCreateMgr::walkMapActorsInBox_` | `0x02004EC4` | Decompiled (verify deferred) |
| `ActorCreateMgr::createForAreaEnter_` | `0x0200684C` | Decompiled (verify deferred) |
| `ActorCreateMgr::createForAreaEnterB_` | `0x02006F18` | Decompiled (verify deferred) |
| `ActorCreateMgr::spawnAreaEnterCourseTaskTail_` | `0x02005978` | Decompiled (verify deferred) |
| `ActorCreateMgr::spawnAreaEnterCourseTaskTailB_` | `0x02006B28` | Decompiled (verify deferred) |
| `ActorCreateMgr::spawnAreaEnterDeferredQueuedRows_` | `0x0200613C` | Decompiled |
| `ActorCreateMgr::spawnAreaEnterCourseTaskTailA_` | `0x02005B7C` | Decompiled (verify deferred) |
| `ActorCreateMgrPrePack::prePackZBiasMapObjWithLayer_` | `0x02004AC0` | Decompiled |
| `ActorCreateMgrPrePack::prePackZBiasMapObjNoLayer_` | `0x02004B38` | Decompiled |
| `ActorCreateMgrPrePack::prePackZBiasActorWithLayer_` | `0x02004BB0` | Decompiled |
| `ActorCreateMgrPrePack::prePackZBiasActorNoLayer_` | `0x02004C28` | Decompiled |
| `ActorCreateMgr::spawnFromMapActorData_` | `0x02004C84` | Decompiled |
| `ActorCreateMgr::update_` | `0x02007A5C` | Decompiled |

Source: `include/actor/ActorCreateMgr.h`, `src/actor/ActorCreateMgr.cpp`; area-enter partition reset in `include/actor/ActorCreateMgrInit.h`, `src/actor/ActorCreateMgrInit.cpp`; CourseTask player-mode-3 enter tail in `include/actor/ActorCreateMgrEnterTail.h`, `src/actor/ActorCreateMgrEnterTail.cpp`; path-A player-mode-2 enter tail in `include/actor/ActorCreateMgrEnterTailA.h`, `src/actor/ActorCreateMgrEnterTailA.cpp`; player-mode-2 enter tail path B in `include/actor/ActorCreateMgrEnterTailB.h`, `src/actor/ActorCreateMgrEnterTailB.cpp`; deferred enter-row consumer in `include/actor/ActorCreateMgrDeferred.h`, `src/actor/ActorCreateMgrDeferred.cpp`; box walk in `include/actor/ActorCreateMgrWalk.h`, `src/actor/ActorCreateMgrWalk.cpp`; deferred mid-list flush in `include/actor/ActorCreateMgrRegionA.h`, `src/actor/ActorCreateMgrRegionA.cpp`; deferred high-list flush in `include/actor/ActorCreateMgrRegionB.h`, `src/actor/ActorCreateMgrRegionB.cpp`; path B in `include/actor/ActorCreateMgrEnterB.h`, `src/actor/ActorCreateMgrEnterB.cpp`; per-frame spawn in `include/actor/ActorCreateMgrUpdate.h`, `src/actor/ActorCreateMgrUpdate.cpp`. Spawn pre-pack Z helpers in `include/actor/ActorCreateMgrPrePack.h`, `src/actor/ActorCreateMgrPrePack.cpp` (retail `ActorCreateMgr` methods; not merged into `ActorCreateMgr.h` yet).

## AreaTask

| Symbol | Address | Status |
| --- | --- | --- |
| `AreaTask::AreaTask` | `0x024B5398` | Decompiled |
| `AreaTask::~AreaTask` | `0x024B5254` | Decompiled |
| `AreaTask::setLoopType` | `0x024B5B20` | Decompiled |
| `findMapActorAreaHook_1E6ForCurrentArea` | `0x024B6320` | Decompiled (verify deferred) |
| `AreaTask::setupMapActorAreaHook_1E6` | `0x024B5B84` | Decompiled (verify deferred) |
| `AreaTask::setCourseOut` | `0x024B814C` | Decompiled |
| `AreaTask::getLoopPosX` | `0x024B8034` | Decompiled |

Source: `src/game/AreaTask.cpp`; area-hook MapActor helpers in `src/game/AreaTaskMapActor.cpp`.
Ctor/dtor harness blocked on nested memset mocks and destructor vptr dispatch; `setLoopType`, `setCourseOut`, and `getLoopPosX` verify in `tools/verify/units/area_task_set_loop_type.txt`.

## Bg (map)

| Symbol | Address | Status |
| --- | --- | --- |
| `BgUnitTableMgr::initialize` | `0x0268E888` | Decompiled |
| `BgUnitTableMgr::getGrid` | `0x0268E970` | Decompiled |
| `BgUnitTableMgr::getBoundUnitArchive_` | `0x0268E944` | Decompiled (verify deferred) |
| `BgUnitTableMgr::loadLayerBlockGroupSlotHalf_` | `0x0268E8E0` | Decompiled (verify deferred) |
| `BgUnitTableMgr::resolveUnitStreamPtr_` | `0x0268E914` | Decompiled (verify deferred) |
| `BgUnitTableMgr::loadFlatUnit_` | `0x0268E99C` | Decompiled (verify deferred) |
| `BgUnitTableMgr::storeFlatUnit_` | `0x0268E9D0` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter93_` | `0x026973AC` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter92_` | `0x02697130` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter91_` | `0x02696F64` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter90_` | `0x02696D1C` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter83_` | `0x02696A7C` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter82_` | `0x02696810` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter81_` | `0x0269657C` | Decompiled (verify deferred) |
| `BgUnitGrid::applyPackedTileWriter80_` | `0x0269631C` | Decompiled (verify deferred) |
| `BgUnitGrid::loadPendingUnitHalfword_` | `0x02695A80` | Decompiled (verify deferred) |
| `BgUnitGrid::rewriteLayeredPendingUnit_` | `0x02695AC4` | Decompiled (verify deferred) |
| `BgUnitGrid::probeLayeredNeighborCol_` | `0x02697EF4` | Decompiled (verify deferred) |
| `BgUnitGrid::probeLayeredNeighborRow_` | `0x02697FF0` | Decompiled (verify deferred) |
| `BgUnitGrid::probeLayeredNeighborBoth_` | `0x026980EC` | Decompiled (verify deferred) |
| `BgUnitGrid::precommitLayeredApply_` | `0x026982D0` | Decompiled (verify deferred) |
| `BgUnitGrid::commitApplyUnitHalfword_` | `0x02698454` | Decompiled (verify deferred) |
| `BgUnitGrid::stampUnitCell_` | `0x02695B5C` | Decompiled (verify deferred) |
| `BgUnitGrid::stampStreamRowForward_` | `0x02695BDC` | Decompiled (verify deferred) |
| `BgUnitGrid::stampStreamRowReverse_` | `0x02695E00` | Decompiled (verify deferred) |
| `BgUnitGrid::stampStreamSegmented_` | `0x02696018` | Decompiled (verify deferred) |
| `BgUnitGrid::stampStreamCellsMode23_` | `0x02696268` | Decompiled (verify deferred) |
| `BgUnitGrid::stampStreamCells_` | `0x0269616C` | Decompiled (verify deferred) |
| `BgUnitGrid::finishApplyStreamHeavy_` | `0x026977AC` | Decompiled (verify deferred) |
| `BgUnitGrid::finishApplyStreamLight_` | `0x02697548` | Decompiled (verify deferred) |
| `BgUnitGrid::applyArchiveRecord_` | `0x02697EDC` | Decompiled (verify deferred) |
| `BgUnitGrid::initApplyLayerSlots_` | `0x02697934` | Decompiled (verify deferred) |
| `BgUnitGrid::wireApplyLayerSlots_` | `0x02697A48` | Decompiled (verify deferred) |
| `BgUnitGrid::setupCreateBuffers_` | `0x026952A4` | Decompiled (verify deferred) |
| `BgUnitGrid::clearParseDwordSlots_` | `0x02695334` | Decompiled (verify deferred) |
| `BgUnitGrid::clearParseBlockTables_` | `0x02695374` | Decompiled (verify deferred) |
| `BgUnitGrid::allocBlockUnitBuffer_` | `0x026953C4` | Decompiled (verify deferred) |
| `BgUnitGrid::prepAreaBlockBuffers_` | `0x02695468` | Decompiled (verify deferred) |
| `BgUnitGrid::initParseArchive_` | `0x02695650` | Decompiled (verify deferred) |
| `BgUnitGrid::walkArchiveImage_` | `0x02695678` | Decompiled (verify deferred) |
| `BgUnitGrid::parseArchive_` | `0x026957D0` | Decompiled (verify deferred) |
| `BgUnitGrid::create` | `0x02695844` | Decompiled (verify deferred) |
| `BgUnitGrid::getBlockKey` | `0x026958D0` | Decompiled |
| `BgUnitGrid::getUnitPtr` | `0x02695900` | Decompiled |
| `Bg::getUnit` | `0x02684F74` | Decompiled |
| `Bg::getUnitCurrentCdFile` | `0x02685000` | Decompiled |
| `Bg::getBgCheckData` | `0x026850F0` | Decompiled |
| `Bg::setUnitCurrentCdFile` | `0x026854A8` | Decompiled |
| `Bg::encodeUnitCode_` | `0x026953B0` | Decompiled (verify deferred) |
| `Bg::remapUnitProbe_` | `0x0268ED74` | Decompiled (verify deferred) |
| `Bg::lookupRefreshUnitNibbleHalfword_` | `0x02695984` | Decompiled (verify deferred) |
| `Bg::fillRefreshUnitCellScratch_` | `0x02685288` | Decompiled (verify deferred) |
| `Bg::refreshUnitCell_` | `0x02685310` | Decompiled (verify deferred) |
| `Bg::setUnit` | `0x02685378` | Decompiled |
| `BgRenderer::initialize` | `0x0268F7F0` | Decompiled (verify deferred) |

Sources: `include/map/Bg.h`, `include/map/BgUnitTableMgr.h`, `include/map/BgUnitGrid.h`, `src/map/Bg.cpp`, `src/map/BgUnitTableMgrFlat.cpp`, `src/map/BgUnitGrid.cpp`, `src/map/BgUnitGridCommit.cpp`, `src/map/BgUnitGridApply.cpp`, `include/map/BgRenderer.h`, `src/map/BgRendererInitialize.cpp`. Tile grid read/write for phase 2b hot-reload; `BgUnitTableMgr::initialize` / `getGrid` via `verify.py --src vendor/decomp/src/map/Bg.cpp -only 0268E888` / `0268E970`; `getUnit` / `getUnitCurrentCdFile` verify in `tools/verify/units/bg_get_unit.txt`; `getBlockKey` / `getUnitPtr` in `tools/verify/units/bg_unit_grid.txt`; `getBgCheckData` via `verify.py --src vendor/decomp/src/map/Bg.cpp -only 026850F0`; `setUnit` / `setUnitCurrentCdFile` via `verify.py --src vendor/decomp/src/map/Bg.cpp -only 02685378` / `026854A8`. `BgUnitGrid::create` and `BgRenderer::initialize` bodies landed; harness `02695844` / `0268F7F0` verify deferred.

## Scene and MainGame / SaveMgr / ResMgr

| Symbol | Address | Status |
| --- | --- | --- |
| `sub_02029B9C` | `0x02029B9C` | Decompiled |
| `Scene::setNextScene` | `0x02994164` | Decompiled |
| `Scene::setCourse_Story` | `0x029941D0` | Decompiled |
| `resetMainGameRunState` | `0x029CF2D0` | Decompiled |
| `copySaveRecordIntoMainGame` | `0x029CF590` | Decompiled |
| `ResMgr::loadCourseResPack` | `0x029D3150` | Decompiled |
| `ResMgr::CourseArchiveResHolder::CourseArchiveResHolder` | `0x029D30EC` | Decompiled |
| `ResMgr::CourseArchiveResHolder::~CourseArchiveResHolder` | `0x029D414C` | Declared |
| `ResMgr::unload` | `0x029D3D48` | Decompiled |
| `ResMgr::remove` | `0x029D3FE4` | Decompiled |
| `SaveMgr::writeDefaultPlayerCharacterTables` | `0x029D7200` | Decompiled |
| `SaveMgr::sanitizeRecord` | `0x029D727C` | Decompiled |
| `SaveMgr::applySaveFile` | `0x029D7648` | Decompiled |
| `SaveMgr::clearPersonalSavedata` | `0x029D6F54` | Decompiled |
| `SaveMgr::setPersonalSavedataVersion` | `0x029D8264` | Decompiled |
| `SaveMgr::startReadPersonalSavedata` | `0x029D82D4` | Decompiled |
| `SaveMgr::readPersonalSavedata` | `0x029D9AD8` | Sketched |
| `SaveMgr::startWritePersonalSavedata` | `0x029D8394` | Sketched |
| `SaveMgr::writePersonalSavedata` | `0x029D9CBC` | Sketched |
| `SaveMgr::normalizePersonalSavedataVersion` | `0x029D9ABC` | Decompiled |
| `crc32OverBytes` | `0x029F19C4` | Sketched |
| `verifyCrcTrailer` | `0x029E2924` | Sketched |
| `recomputeCrcTrailer` | `0x029E2994` | Sketched |

Sources: `src/scene/Scene.cpp`, `Scene_sub_02029B9C.cpp`, `src/system/MainGame.cpp`, `SaveMgr.cpp`, `ResMgr.cpp`.

`sub_0299477C` (`0x0299477C`) was decompiled then removed when `sub_02029B9C` was rewritten as structured scene-transition BGM dispatch.
`Scene::setNextScene` still calls that address through `decomp::call`.

## Boss demo (FinalKoopa path)

| Symbol | Address | Status |
| --- | --- | --- |
| `BossDemo::execute` | `0x0202E578` | Decompiled |
| `BossDemo::tryStartBattleStDemoFromReady_` | `0x0202E5B8` | Decompiled |
| `BossDemo::executeState_Ready` | `0x0202E754` | Decompiled |
| `BossDemo::checkPlayerCrossedDemoScrollLine_` | `0x0202F78C` | Declared |
| `BossDemo::checkBattleStDemo` | `0x0202F79C` | Declared |
| `BossDemo::bossSearch` | `0x0202F7A4` | Declared |
| `FinalKoopa::registerCollisionSensors_` | `0x02091014` | Declared |
| `FinalKoopaDemo::FinalKoopaDemo` | `0x02091B20` | Declared |
| `FinalKoopaDemo::execute` | `0x02091C80` | Decompiled |
| `FinalKoopaDemo::executeState_Ready` | `0x02091CE4` | Decompiled |
| `FinalKoopaDemo::finalizeState_Ready` | `0x02091CE8` | Declared |
| `FinalKoopaDemo::initializeState_BattleStDemo` | `0x02091D60` | Declared |
| `FinalKoopaDemo::checkAllPlayersAtDemoWalkTargets_` | `0x020920A8` | Sketched |
| `FinalKoopaDemo::executeState_BattleStDemo` | `0x020924D8` | Declared |
| `FinalKoopaDemo::finalizeState_BattleStDemo` | `0x02092EDC` | Declared |
| `FinalKoopaDemo::findFinalKoopaBossForDemo_` | `0x02092FA0` | Sketched |
| `FinalKoopaDemo::executeState_BattleEdDemo` | `0x020933A0` | Declared |
| `FinalKoopaDemo::checkPlayerCrossedDemoScrollLine_` | `0x02093EBC` | Sketched |
| `FinalKoopaDemo::bossSearch` / `FinalKoopaJr::findForDemo_` | `0x02093F20` | Sketched |
| `FinalKoopaDemo::initialize` | `0x02093FB8` | Sketched |
| `FinalKoopaDemo::checkBattleStDemo` | `0x020944B4` | Sketched |
| `checkFinalKoopaDemoStoryGate_` | `0x0290FFA8` | Sketched |
| `Prof_24A::Prof_24A` | `0x029DC604` | Declared |
| `Prof_24A::create` | `0x029DC7E4` | Sketched |
| `Prof_24A::getCourseProgressGate_` | `0x029DCF3C` | Sketched |

Sources: `include/boss/*`, `include/actor/Prof_24A.h`, `src/actor/Prof_24A.cpp`, `src/boss/BossDemo.cpp`, `FinalKoopaDemo.cpp`, `FinalKoopaStoryGate.cpp`.

## PlayerPosTable / PlayerMgr (finale scroll helpers)

| Symbol | Address | Status |
| --- | --- | --- |
| `PlayerPosTable::initSlots_` | `0x028F2078` | Declared |
| `PlayerPosTable::instance` | `0x028F20C4` | Declared |
| `PlayerPosTable::registerPlayer_` | `0x028F2188` | Sketched |
| `PlayerPosTable::unregisterPlayer_` | `0x028F21DC` | Declared |
| `PlayerPosTable::getWorldPos_` | `0x028F2234` | Declared |
| `PlayerPosTable::~PlayerPosTable` | `0x028F22AC` | Declared |
| `PlayerMgr::setPlayer` (register path) | `0x02917FD8` | Declared |
| `PlayerMgr` clear / unregister path | `0x02918028` | Declared |
| `PlayerPosTable::getPlayerObjectForPos_` | `0x0291807C` | Declared |

Instance pointer storage is at `0x101E1E14`.
The disposer list head is at `0x101E1E18`.
Sources: `include/player/PlayerPosTable.h`, `PlayerMgr.h`.

## State dispatch notes

Upstream already shipped `src/state/StateImpl.cpp`.
Port notes below document retail layout.
They are not new Abood bodies.

| Symbol | Address | Notes |
| --- | --- | --- |
| `FState::getStateID` | `0x0200AF48` | Documented in `include/state/FState.h` |
| `stateFStateExecute_` (`IState::execute`) | `0x0200AF50` | Documented; routed in `StateImpl.cpp` |
| `StateMethod::executeStateMethod` | `0x029C4A80` | Documented null-`mState` return and actor `+0x17B0` layout |

## How this list was built

IrishBruse commits whose subjects start with `Decompile`, `Declare`, or `Name ResMgr`, plus the FinalKoopa and FState documentation commits.
Exclude AboodXD `Decompile` history (player, actor collision, graphics, and the rest of red-pro2).
Exclude vendored trees under `lib/`.
Exclude header syncs that only mirror nsmbu remotes.
