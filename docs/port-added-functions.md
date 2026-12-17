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

Source: `src/game/CourseTask.cpp` (handwritten structured bodies).
Harness for ctor/dtor is blocked on sead task vtables.

## AreaTask

| Symbol | Address | Status |
| --- | --- | --- |
| `AreaTask::AreaTask` | `0x024B5398` | Decompiled |
| `AreaTask::~AreaTask` | `0x024B5254` | Decompiled |

Source: `src/game/AreaTask.cpp`.
Harness blocked on nested memset mocks (ctor) and destructor vptr dispatch (dtor).

## Scene and MainGame / SaveMgr / ResMgr

| Symbol | Address | Status |
| --- | --- | --- |
| `sub_02029B9C` | `0x02029B9C` | Decompiled |
| `Scene::setNextScene` | `0x02994164` | Decompiled |
| `Scene::setCourse_Story` | `0x029941D0` | Decompiled |
| `resetMainGameRunState` | `0x029CF2D0` | Decompiled |
| `copySaveRecordIntoMainGame` | `0x029CF590` | Decompiled |
| `ResMgr::loadCourseResPack` | `0x029D3150` | Decompiled |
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
