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
| CourseData / CourseDataFile | 9 | 0 (+1 sketched) |
| FieldGame / FieldPlayerData / InfoStats | 14 | 0 |
| CourseTask | 4 | 0 |
| AreaTask | 7 | 0 |
| ActorCreateMgr | 12 | 4 |
| Bg (map) | 39 | 0 |
| Scene / MainGame / SaveMgr / ResMgr | 16 | 1 |
| Boss demo (FinalKoopa path) | 5 | 12 |
| PlayerPosTable / PlayerMgr helpers | 0 | 8 |
| State dispatch (layout notes) | 0 | 3 (documented) |
| **Total (excl. state notes)** | **116** | **26** |

## Focus

Current port work includes level hot-reload ownership (`CourseTask` / `AreaTask` ctor and dtor), course-archive member registration into ResMgr, per-slot `courseN.bin` load plus `CourseDataFile::parse` for in-slot reparses, and the finale Bowser demo path.

- `CourseTask` and `AreaTask` construct/destroy in-object state only.
  Pack load stays in `CourseTask::prepare` and `ResMgr::loadCourseResPack`.
- Ready / execute stubs exist for `BossDemo` and `FinalKoopaDemo`.
- `Prof_24A::create` and `PlayerPosTable::registerPlayer_` are sketched; remaining PlayerPosTable helpers stay declared only.
- BattleStDemo / BattleEdDemo bodies for `FinalKoopaDemo` stay declared only (skipped as low-value / poorly mapped for sketch).

Course load is already decompiled.
FieldGame checkpoint and coin helpers are already decompiled.
`CourseTask::prepare` and the Scene / SaveMgr bodies for that path are already decompiled.

## Recently landed

- `formatCoursePackName` (`0x0269A2B4`) sketched.
  Cafe SafeString for `loadCourseResPack`: cstr@+0 / vtable `0x100B703C`@+4.
  Mid-session pack reload: null ResMgr+0x10, pass explicit heap; tree unload only if Pa*/actor keys must refresh.
  No CourseTask-owned pack-name buffer to reuse.
- `ActorMgr::destroy` (`0x020098A8`) sketched (upstream body kept).
  Soft-reload teardown keeps players/mounted Yoshi.
  Sole retail caller is `AreaTask` exit `0x024B7F14`.
  Do not re-`initialize`.
  Pair with `createForAreaEnter_` / `B_` after `loadRecordCourseFiles` (`setLoopType` alone does not spawn).
  `include/actor/ActorMgr.h`, `src/actor/ActorMgr.cpp`.
- `ResMgr::unload` (`0x029D3D48`) / `remove` (`0x029D3FE4`) / `CourseArchiveResHolder` dtor (`0x029D414C`) EAs annotated (lookup only).
  Course-archive clear is holder dtor → `ResMgr::sInstance` `+0x10`.
  Free twin of heap alloc `0x29F18DC` is `0x029F1748`.
  `clearTables_` does not free old `+0x3B0` slots.
  Mid-session `initialize` would leak 12×64KB.
- `ActorCreateMgr::update_` (`0x02007A5C`) decompiled: per-frame MapActor table walk, scroll visibility / screen-cull spawn paths, `spawnFromMapActorData_`, guest tails `0x02007204` / `0x0200724C` / `0x02007294` / `0x02007350`. **Next:** verify harness, name frame-suppressor helpers. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrUpdate.cpp`.
- `ActorCreateMgr::createForAreaEnter_` (`0x0200684C`) decompiled: area-enter path A — full spawn-state reset, deferred queue seed at `+0x422` / `+0xD82`, dual `decomp::call` `0x02004EC4` (modes `3`/`2`, second pass reloads `getFile` guest cursor `+0x20`), region flushes `0x0200550C` / `0x02005734` (mode `2`), sketched `CourseTask` tails via `decomp::call`. **Next:** verify harness. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgr.cpp`.
- `ActorCreateMgr::createForAreaEnterB_` (`0x02006F18`) decompiled: area-enter path B — `ActorStatus` byte `+0x14` gate, dual-pass 6-bit spawn-flag mask (slot `0` loop), `resetAreaEnterPartitionTable_`, dual `walkMapActorsInBox_` via `decomp::call` (walk modes `5`/`4`), region flushes mode `4`, `CourseTask` tails via `decomp::call` with reload after mode `3`. **Next:** verify harness. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrEnterB.cpp`.
- `ActorCreateMgr::walkMapActorsInBox_` (`0x02004EC4`) decompiled: area-enter MapActor walk — visibility box from `BgScrollMgr`, `walk_mode` defer vs overlap branches, `findAreaIdForOverlappingBox_` when mode bit 2 set, `spawnFromMapActorData_` on match. **Next:** verify harness; decompile guests `0x020048C8` / `0x020048D8` / `0x02004924`. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrWalk.cpp`.
- `ActorCreateMgr::spawnDeferredWalkListMid_` (`0x0200550C`) decompiled: mid defer flush (`+0x20` counter); retail `rlwinm` bit @c 0x2 (`spawn_mode & 2`) selects area-filtered spawn via probe AABB and `findAreaIdForOverlappingBox_`, else blind `spawnFromMapActorData_` (path-B mode @c 4). **Next:** verify harness (`spawnFromMapActorData_` nested call trace). Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrRegionA.cpp`.
- `ActorCreateMgr::spawnDeferredWalkListHigh_` (`0x02005734`) decompiled (sibling): same `spawn_mode & 0x2` branch polarity as mid (`0x02005788`). **Next:** verify harness. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrRegionB.cpp`.
- `ActorCreateMgr::spawnAreaEnterDeferredQueuedRows_` (`0x0200613C`) decompiled: drains `+0x422` deferred enter rows (300 indexed slots plus overflow slot `0`, sentinel `0xFF`) and the embedded `CourseDataFile` `0x960..0x984` float slice under the area-enter visibility box; `Profile::get` overlap for `cProfileID_ActorCoin` / `cProfileID_1AA`, spawn through guests `0x02005F54` / `0x02006040`. **Next:** verify harness, decompile/name guests `0x02005F54` / `0x02006040`, wire enter callers off raw guest call. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrDeferred.cpp`.
- `ActorCreateMgr::spawnAreaEnterCourseTaskTailB_` (`0x02006B28`) decompiled: path-B `CourseTask` player-mode-2 enter tail — `0x024BC2DC` spawn-table walk, `+0xD82` processed-flag gate, partition/`0x0269A020` probe, guest `0x02685078` / `0x02685378`, deferred `+0x422` queue; from `createForAreaEnterB_`. **Next:** verify harness, name `0x02685078`. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrEnterTailB.cpp`.
- `ActorCreateMgr::spawnAreaEnterCourseTaskTailA_` (`0x02005B7C`) decompiled: path-A `CourseTask` player-mode-2 enter tail — `[0, 0x960)` spawn slice, partition gate at `+0x1360`, `decomp::call` guests `0x02685078` / `0x02685378`, deferred queue at `+0x422` / `+0xD82`. **Next:** verify harness, name guest `0x02685078`. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrEnterTailA.cpp`.
- `ActorCreateMgr::spawnAreaEnterCourseTaskTail_` (`0x02005978`) decompiled: shared area-enter `CourseTask` player-mode-3 tail — `TouchDrcMgr` counter/slot updates, `CourseInfo` match bytes, guest `0x0200595C` / `0x024BC2DC` / `0x02893FB8` on embedded `0x960` / `0x984` spawn slices; unused path A/B `enter_mode`. **Next:** verify harness. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrEnterTail.cpp`.
- `CourseDataFile::findAreaIdForOverlappingBox_` (`0x02699D88`) decompiled: AreaData table walk with `getAreaBox_` and four-axis `sead::BoundBox2f` overlap; first hit writes `AreaData::id` and returns true. **Next:** autoglue / wire `ActorCreateMgr::walkMapActorsInBox_` and deferred region helpers off guest `0x2699D88`. Verify **deferred** (Phase 2b). `src/map/CourseData.cpp`.
- `ActorCreateMgr::resetAreaEnterPartitionTable_` (`0x02004880`) decompiled: area-enter reset slice — `0xFF` fill of `0x100` bytes at `+0x1360`, dword `+0x2C` cleared; called from both enter paths before larger table/memset work. **Next:** wire enter sketches off `resetAreaEnterPartitionTable_` instead of raw guest `0x02004880`, name typed field at `+0x1360`. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrInit.cpp`.
- **ActorCreateMgr spawn pre-pack Z quad** (`0x02004AC0`–`0x02004C28`) decompiled in `ActorCreateMgrPrePack`: MapObj vs actor profile and `MapActorData::layer` select stagger counter `+0x1C` / `+0x18` / `+0x14` / `+0x10`, rodata linear bias, nested bump helpers via `decomp::call`. **Next:** name typed counters on `ActorCreateMgr`, merge helpers into `ActorCreateMgr` when autoglue allows. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgrPrePack.cpp`.
- `ActorCreateMgr::spawnFromMapActorData_` (`0x02004C84`) decompiled: `ActorCreateMgrPrePack` dispatch, `ActorCreateParam` fill, `createImmediately`, spawn-flag `|= 3`, player-mode-3 first-spawn hook. **Next:** verify harness, name actor `+0x0F` / `+0x20E` / secondary vtable `+0x4C`. Verify **deferred** (Phase 2b). `src/actor/ActorCreateMgr.cpp`.
- `BgUnitGrid::probeLayeredNeighborBoth_` (`0x026980EC`) decompiled: conditional up/down and left/right cardinal `getUnitPtr` sampling (down omitted for interior rows before horizontal leg), PRNG stream-mix loop rejects pending values matching up to four neighbors; `precommitLayeredApply_` calls this directly on walk-mode both-axis probe. Verify **deferred**. `src/map/BgUnitGridCommit.cpp`.
- `BgUnitGrid::probeLayeredNeighborRow_` (`0x02697FF0`) decompiled: up/down `getUnitPtr` neighbors on apply cursor col/row, PRNG stream-mix loop rejects pending values matching either neighbor; `precommitLayeredApply_` calls this directly on walk-mode row probe. Verify **deferred**. `src/map/BgUnitGridCommit.cpp`.
- **BgUnitGrid packed tile writer stamp wiring:** `applyPackedTileWriter80_`–`93_` call decompiled `stampUnitCell_` (`0x02695B5C`) and `stampStreamCells_` (`0x0269616C`) directly (no in-file `decomp::call`). Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::probeLayeredNeighborCol_` (`0x02697EF4`) decompiled: left/right `getUnitPtr` neighbors on apply cursor col/row, PRNG stream-mix loop rejects pending values matching either neighbor; `precommitLayeredApply_` calls this directly on walk-mode col probe. Verify **deferred**. `src/map/BgUnitGridCommit.cpp`.
- **BgUnitGrid apply path wiring (Phase 2b):** `applyArchiveRecordPacked_`, `stampUnitCell_`, and `getUnitPtr` call decompiled layer-slot init/wire, packed writers `0x80`–`0x93`, `commitApplyUnitHalfword_`, and `getBlockKey` directly instead of `decomp::call`. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- **BgUnitGrid stream stamp wiring:** `stampStreamCellsMode23_` → `stampUnitCell_`; `finishApplyStreamLight_` / `finishApplyStreamHeavy_` → `stampStreamCells_` (no in-file `decomp::call` at `0x02695B5C` / `0x0269616C`). Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::precommitLayeredApply_` (`0x026982D0`) decompiled: walk mode `+0xC06` and stream index `+0xC08` select layered neighbor probes or PRNG stream-mix into pending `+0xC10` before remap in `commitApplyUnitHalfword_`; caller now invokes this directly. Verify **deferred**. `src/map/BgUnitGridCommit.cpp`.
- `BgUnitGrid::stampStreamSegmented_` (`0x02696018`) decompiled: triplet/tag bound mismatch path — leading plain stamps to `triplet_bound`, layered wrap through tag band, trailing plain from `tag_bound`, restore apply col; `stampStreamCells_` calls this directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::stampStreamRowReverse_` (`0x02695E00`) decompiled: negative full-row unit-stream fill with backward row-tag opcode `4` scan, layered then plain `stampUnitCell_` passes, col restore and row bump; `stampStreamCells_` calls this directly on the reverse whole-row branch. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::rewriteLayeredPendingUnit_` (`0x02695AC4`) decompiled: flat mirror + nibble mask at apply cursor gates layered remap rewrite; `0x0268ED60` / `0x026953B0` refill pending `+0xC10` after successful `0x0268ED74` probe; `commitApplyUnitHalfword_` calls this directly. Verify **deferred**. `src/map/BgUnitGridCommit.cpp`.
- `BgUnitGrid::stampStreamRowForward_` (`0x02695BDC`) decompiled: positive full-row unit-stream fill with row-tag opcode `4` scan, layered then plain `stampUnitCell_` passes, col restore and row bump; `stampStreamCells_` calls this directly on the forward whole-row branch. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::commitApplyUnitHalfword_` (`0x02698454`) decompiled: layered pre-commit / remap rewrite when `layered_commit`, `CourseTask` player-mode gates for units `0x1C`/`0x1E`/`0x2E`, guest-endian halfword store at resolved block sub-cell; `stampUnitCell_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridCommit.cpp`.
- `BgUnitGrid::loadPendingUnitHalfword_` (`0x02695A80`) decompiled: remap key `+0xC22` → guest halfword table `0x100E5D26`, else little-endian u16 from unit-stream index into apply `+0xC10`; `stampUnitCell_` calls this directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::applyPackedTileWriter93_` (`0x026973AC`) decompiled: opcode `0x93` walk-step tile writer — optional `walk_step+0xC` `0x0269616C` stream when `col + alt_reload_c` fits max col (cursor row `row - alt_table_a + 1 - row_count` stepping up), forward `0x02695B5C` span stamps for `row_count` bands with row stepping down; packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::ensureApplyBlockBuffer_` (`0x02695998`) decompiled: cursor col/row → coarse block, `allocBlockUnitBuffer_` on missing key, apply `+0xC0A` / `+0xC1E` sub-cell encoding, `0xFFFF` when col `≥0x400` or row `≥0x200`; `stampUnitCell_` calls this directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::stampUnitCell_` (`0x02695B5C`) decompiled: `loadPendingUnitHalfword_` peeks stream index `+1` into pending slot `+0xC10`, `ensureApplyBlockBuffer_` for cursor col/row, grid u16 commit via `0x02698454` when in range; packed writers and stream stamp helpers still `decomp::call` this address. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::applyPackedTileWriter92_` (`0x02697130`) decompiled: opcode `0x92` walk-step tile writer — row-band `0x02695B5C` stamps right-to-left when span fits max col (up to `row_count` rows), left-edge `walk_step+0xC` `0x0269616C` stream for `alt_table_a` passes, right-edge `walk_step+0x18` stream at `col + col_span` for `row_count` bands (wrap `walk_step+0x20`); packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::stampStreamCellsMode23_` (`0x02696268`) decompiled: scan unit stream to next `0xFE`, `0x02695B5C` stamps `max_col` times with col cursor stepped and restored, row `+0xC0E` bump; `finishApplyStreamLight_` / `Heavy_` call this directly for walk mode `2`/`3`. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::applyPackedTileWriter91_` (`0x02696F64`) decompiled: opcode `0x91` walk-step tile writer — row-band `0x02695B5C` stamps right-to-left when span fits max col (forward band stream indices), left-edge `walk_step+0xC` `0x0269616C` stream when `col + alt_reload_c` fits max col; packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::stampStreamCells_` (`0x0269616C`) decompiled: triplet/tag stream scan from caller stream index, `0x02695BDC` / `0x02695E00` full-row or `0x02696018` segmented `0x02695B5C` stamps; row cursor `+0xC0E` step on segmented path. `finishApplyStreamLight_` / `Heavy_` and packed writers still `decomp::call` this address. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::applyPackedTileWriter90_` (`0x02696D1C`) decompiled: opcode `0x90` walk-step tile writer — optional left `walk_step+0xC` stream fill, row-band `0x02695B5C` stamps with `row - row_count - band` cursors when span fits max col, right-edge `walk_step+0x18` stream when span reaches max col; packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::finishApplyStreamHeavy_` (`0x026977AC`) decompiled: heavy stream `0xFF` opcode finish—cursor seed from base col/row, `max_row` band fills via `0x0269616C` / mode `2`/`3` `0x02696268`, stream cursor resets after reaching entry index; `applyArchiveRecordStream_` calls this directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::finishApplyStreamLight_` (`0x02697548`) decompiled: light stream `0x40` opcode finish—preamble skip, cursor seed from base col/row, row-band `0x0269616C` / mode `2`/`3` `0x02696268` fills; `applyArchiveRecordStream_` calls this directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::applyPackedTileWriter83_` (`0x02696A7C`) decompiled: opcode `0x83` walk-step tile writer — row-band `0x02695B5C` stamps right-to-left with row stepping up to max row, trailing `walk_step+0x18` and right-edge `walk_step+0xC` `0x0269616C` stream fills; packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::allocBlockUnitBuffer_` (`0x026953C4`) decompiled: block key at `+0x404`, `0x29F18DC` `0x200` cell buffer, root pointer from `+0x2404` (overflow slot `0` when `>= 0x101`), `0x100` default cells via `0x026953B0` unit `0xA`; `prepAreaBlockBuffers_` calls this directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::applyPackedTileWriter82_` (`0x02696810`) decompiled: opcode `0x82` walk-step tile writer — row-band `0x02695B5C` stamps with row stepping up to max row, forward `walk_step+0x18` and left `walk_step+0xC` `0x0269616C` stream fills; packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::applyPackedTileWriter81_` (`0x0269657C`) decompiled: opcode `0x81` walk-step tile writer — row-band `0x02695B5C` stamps right-to-left, trailing `walk_step+0x18` and right-edge `walk_step+0xC` `0x0269616C` stream fills; packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::prepAreaBlockBuffers_` (`0x02695468`) decompiled: course file index from grid `+0x241C`, `CourseData::getFile` AreaData bounds vs `0x800` coarse blocks (tile `>> 4` float boxes); overlapping blocks call `allocBlockUnitBuffer_`. `initParseArchive_` calls this directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::applyPackedTileWriter80_` (`0x0269631C`) decompiled: opcode `0x80` walk-step tile writer — row-band `0x02695B5C` stamps, forward `walk_step+0x18` and left `walk_step+0xC` `0x0269616C` stream fills; packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::clearParseBlockTables_` (`0x02695374`) decompiled: `0x800` keys at `+0x404` → `-1`, `0x101` block-root pointers zeroed at grid base, block count `+0x2404` → `0`; `initParseArchive_` calls this directly after `clearParseDwordSlots_`. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::clearParseDwordSlots_` (`0x02695334`) decompiled: four dword slots at grid `+0x2408` cleared to `0xFFFFFFFF`; `initParseArchive_` calls this directly before `clearParseBlockTables_`. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::wireApplyLayerSlots_` (`0x02697A48`) decompiled: pairs with `initApplyLayerSlots_` on the apply-context unit stream—`0xFE` fills per-repeat stream indices into slot head tables, layer resets store one index at the target head. Packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::setupCreateBuffers_` (`0x026952A4`) decompiled: optional `0x2420` root via `0x029F1594`, `addic`-gated side news (`0x404` / `0x2000` / `0x10`), `(file, layer)` at grid `+0x241C` / `+0x2418`; `create` calls this directly before `parseArchive_`. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::initApplyLayerSlots_` (`0x02697934`) decompiled: apply-context unit-byte walk (`0xFE` / skip-triplet / `0x84` / `0x85`) fills three layer slots and patches heads from `apply_ctx + layer*0x400` when repeat > 0. Packed `applyArchiveRecord_` still `decomp::call`s this address. Verify **deferred**. `src/map/BgUnitGridApply.cpp`.
- `BgUnitGrid::initParseArchive_` (`0x02695650`) decompiled: `clearParseDwordSlots_`, `clearParseBlockTables_`, then `prepAreaBlockBuffers_`; `parseArchive_` calls this body directly. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitTableMgr::getBoundUnitArchive_` (`0x0268E944`) decompiled: guest bound course-archive image pointer at manager `+0x10` (`0xC` file stride, `0x4` per layer; clamps when `file >= 4` or `layer >= 3`, same as `getGrid`). **Verify deferred.** `parseArchive_` still uses `decomp::call` to this address. `src/map/BgUnitTableMgr.cpp`.
- `BgUnitTableMgr::resolveUnitStreamPtr_` (`0x0268E914`) decompiled: `this+0xB0` unit-stream resident slot (`0x10` layer / `0x4` block group, PPC clamps), guest base plus `byte_offset` for archive walk cursors. **Verify deferred.** `walkArchiveImage_` still uses `decomp::call` to this address. `src/map/BgUnitTableMgrFlat.cpp`.
- `createMapActorAreaHookLayout` (`0x025C0930`) decompiled: `0xEA8` heap factory for MapActor `0x1E6` hook UI — `AnimLayoutBase` + one `Animation`, tail vtable at `+0xEA4`; wired from `setupMapActorAreaHook_1E6` into `AreaTask` guest `0xBD8`. `src/game/AreaTaskMapActor.cpp`; verify **deferred**.
- `BgUnitGrid::applyArchiveRecord_` (`0x02697EDC`) decompiled: unit-stream lead-byte dispatch, guest layer parse passes, opcode `0x80`–`0x93` tile writers into grid block tables; nested from `walkArchiveImage_`. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `BgUnitGrid::walkArchiveImage_` (`0x02695678`) decompiled: archive image stride walk, manager slot triplets, `applyArchiveRecord_` into grid block tables; nested from `parseArchive_`. Verify **deferred**. `src/map/BgUnitGrid.cpp`.
- `findMapActorAreaHook_1E6ForCurrentArea` (`0x024B6320`) decompiled: current course file + area id, linear `0x1E6` MapActor walk until `(param_0 >> 28) == area`; returns actor pointer or null. `src/game/AreaTaskMapActor.cpp`; verify **deferred** (pairs with `setupMapActorAreaHook_1E6` bounds/low-nibble setup).
- `BgUnitGrid::parseArchive_` (`0x026957D0`) decompiled: `initParseArchive_`, bound archive `0x0268E944`, then `walkArchiveImage_` from `(archive_image, file, layer)` on grid root after `create` buffer setup. Verify **deferred**. `src/map/BgUnitGrid.cpp`; nested from `BgUnitGrid::create`.
- `BgUnitGrid::create` (`0x02695844`) decompiled: `0x29F1858` alloc `0x2420`, buffer setup `0x026952A4`, then `parseArchive_`. Verify **deferred**. `src/map/BgUnitGrid.cpp`; phase 2b factory used from `buildLayerGrids_`.
- `CourseDataFile::getAreaBox_` (`0x02699C54`) decompiled: tile offset/size → flipped-Y `sead::BoundBox2f` with caller `delta` (rodata `0x100E6030`). Verify **deferred**. Nested from `getAreaData`.
- `CourseDataFile::getAreaData` (`0x02699D00`) decompiled: AreaData block walk (`0x1C` stride, id at `+0xC`), optional bound box via `getAreaBox_`. Verify **deferred**. Phase 2b area lookup (`AreaTask::setupMapActorAreaHook_1E6` and DV mgr).
- `BgRenderer::initialize` (`0x0268F7F0`) decompiled: course-prepare GPU path for the `BgRenderer` singleton (`0x101DAFE8`); shader lookup, index/vertex setup, heap tile buffers, display-list style binds via guest `decomp::call`. `src/map/BgRendererInitialize.cpp`. Verify **deferred** (~88/100 mem on heap buffers before harness pause).
- `BgUnitTableMgr::loadCourseGridMeta_` (`0x0268E224`) decompiled: `CourseData::getFile` image base table on guest stack, per-file × four layers into `this+0xF0` slots (`OSBlockMove` import `0xC0D0F722`, capped strlen, prepare via formatter `+0x14`, trailing `0` byte). Verify `0268E224` ok (100 cases, seed 1). Parent harness seeds meta slots and emulates `OSBlockMove` for differential compare.
- `BgUnitTableMgr::bindUnitArchives_` (`0x0268E3C8`) decompiled: course-file path format + `0x029D33EC` into `this+0x10`, per-layer meta via `0x0268E3A0` with `0x029D3CF4` or zero into `this+0x70` / `this+0xB0`. Verify `0268E3C8` ok (100 cases, seed 1). `initialize` still `decomp::call`s this address.
- `BgUnitTableMgr::buildLayerGrids_` (`0x0268E734`) decompiled: `+0x10` residency gate, guest lookup `0x02A0C1FC` + grid create `0x02695844`, `vm_st32` into `this+0x40` (same index clamps as `getGrid`). Verify `0268E734` ok (100 cases, seed 1). `initialize` still ends with `decomp::call` to this address.
- `BgUnitTableMgr::clearTables_` (`0x0268E16C`) decompiled: `0x29F18DC` alloc, `0x8000` forward `vm_st16` clears, `vm_st32` into `this+0x3B0` slot table (PPC offset clamps). Verify `0268E16C` ok (100 cases, seed 1). `initialize` still `decomp::call`s this address.
- `BgUnitTableMgr::initialize` (`0x0268E888`) decompiled: four nested guest inits (`0x0268E16C` / `0x0268E224` / `0x0268E3C8` / `0x0268E734`) with the same `param` on first and last; returns `1`. Verify `0268E888` ok (100 cases, seed 1). `CourseTask::prepare` path before Bg collision tables.
- `Bg::getBgCheckData` (`0x026850F0`) decompiled: `Bg+0x10` table offset `(x << 3) & 0x1FF8`, `u64` via `vm_ld32`; optional `0x0268EDB8` when `y != 0` (guest compares `r5`). Verify `026850F0` ok (100 cases, seed 1). Phase 2b `BgUnitCode` reads (`Kuribo`, effects, etc.).
- `BgUnitGrid::getBlockKey` (`0x026958D0`) decompiled: coarse `(x, y)` block index into the dword table at grid `+0x404`, `-1` when out of range. Verify `026958D0` ok (100 cases, seed 1). `src/map/BgUnitGrid.cpp`; phase 2b nested from `getUnitPtr`.
- `BgUnitGrid::getUnitPtr` (`0x02695900`) decompiled: block key from `0x026958D0`, grid slot select when key `< 0x101`, sub-tile byte offset from `(x, y)`. Verify `02695900` ok (100 cases, seed 1). `src/map/BgUnitGrid.cpp`; phase 2b grid cell pointer after layer grid resolve.
- `BgUnitTableMgr::getGrid` (`0x0268E970`) decompiled: guest per-file layer grid pointer at manager `+0x40` (`0xC` file stride, `0x4` per layer; clamps when `file >= 4` or `layer >= 3`). Verify `0268E970` ok (100 cases, seed 1). Phase 2b lookup before `0x02695900`.
- `CourseDataFile::getRailPoint` (`0x0269A0F4`) decompiled: `getRailInfo` then RailPoint block base at `0x3C` (`cBlock_RailPoint`) plus `point.start` at RailInfo `+0x2` times `0x14`. Verify **deferred**. Phase 2b rail point array lookup.
- `CourseDataFile::getRailInfo` (`0x0269A0A8`) decompiled: RailInfo block walk (`0xC` stride, id at `+0x0`), unsigned entry-count loop (`mBlock` at `0x38`, count at `0xB0` for `cBlock_RailInfo`). Verify `0269A0A8` ok (100 cases, seed 1). Phase 2b rail metadata lookup.
- `CourseDataFile::getLocation` (`0x0269A020`) decompiled: Location block walk (`0xC` stride, id at `+0x8`), optional bound box via `decomp::call` to `0x02699F70`. Verify `0269A020` ok (100 cases, seed 1). Phase 2b location / trigger lookups.
- `Bg::setUnitCurrentCdFile` (`0x026854A8`) decompiled: `CourseInfo::sInstance` file byte at `+0x12`, then `decomp::call` to `setUnit`. Verify `026854A8` ok (100 cases, seed 1). Phase 2b current-file tile write.
- `Bg::encodeUnitCode_` (`0x026953B0`) decompiled: `lhzx` from guest table `0x100E5C10 + unit_index * 2`. **Verify deferred.** `setUnit` still uses `decomp::call` to this address.
- `Bg::remapUnitProbe_` (`0x0268ED74`) decompiled: linear scan of guest remap table `0x100E5478`, scratch index, match / `0xFFFF` sentinel. **Verify deferred.** `setUnit` still uses `decomp::call` to this address.
- `BgUnitTableMgr::loadLayerBlockGroupSlotHalf_` (`0x0268E8E0`) decompiled: `this+0x70` archive index resident slot (`0x10` layer / `0x4` block group, PPC clamps), halfword load at slot index × 2. **Verify deferred.** `walkArchiveImage_` still uses `decomp::call` to this address. `src/map/BgUnitTableMgrFlat.cpp`.
- `BgUnitTableMgr::loadFlatUnit_` (`0x0268E99C`) decompiled: `this+0x3B0` mirror slot (`0xC` file / `0x4` layer, PPC clamps), halfword load at index × 2. **Verify deferred.** `fillRefreshUnitCellScratch_` still uses `decomp::call` to this address. `src/map/BgUnitTableMgrFlat.cpp`.
- `Bg::lookupRefreshUnitNibbleHalfword_` (`0x02695984`) decompiled: guest halfword at `0x100E5D08 + x_nibble_key * 2` for refresh scratch second slot. **Verify deferred.** `fillRefreshUnitCellScratch_` still uses `decomp::call` to this address.
- `Bg::fillRefreshUnitCellScratch_` (`0x02685288`) decompiled: tile index from `(x, y)`, `loadFlatUnit_` / `0x02695984` nested reads into three scratch `u16`s for `refreshUnitCell_`. **Verify deferred.** Nested `0x0268E99C` call unchanged.
- `BgUnitTableMgr::storeFlatUnit_` (`0x0268E9D0`) decompiled: `this+0x3B0` mirror slot (`0xC` file / `0x4` layer, PPC clamps), halfword store at scratch index × 2. **Verify deferred.** Called from `refreshUnitCell_` directly.
- `Bg::refreshUnitCell_` (`0x02685310`) decompiled: nested `0x02685288` tile sample into guest scratch, OR-combine, `storeFlatUnit_` into `BgUnitTableMgr` mirror for current course file / layer. **Verify deferred.** Nested from `setUnit` remap path (`decomp::call` unchanged).
- `Bg::setUnit` (`0x02685378`) decompiled: loop-wrapped tile `x` via `AreaTask::getLoopPosX`, `getUnit` resolve, remap probe `0x0268ED74` / refresh `0x02685310`, unit encode `0x026953B0` with `0x53`/`0x54` specials. Verify `02685378` ok (100 cases, seed 1). Phase 2b tile write path in `src/map/Bg.cpp`.
- `AreaTask::getLoopPosX` (`0x024B8034`) decompiled: guest `mLoopType` at `0x72C`, horizontal wrap via bound min/max at `0x71C`/`0x724`. Verify `024B8034` ok (100 cases, seed 1). Actor/camera loop positioning.
- `AreaTask::setCourseOut` (`0x024B814C`) decompiled: `g_st8(this+0x74D, 1)` course-out flag (same offset cleared in ctor). Verify `024B814C` ok (100 cases, seed 1). Pairs with course-return hooks / directed-open map seeding.
- `AreaTask::setLoopType` (`0x024B5B20`) decompiled: guest `CourseData::getFile`, Options `loop` bit 0 → `mLoopType` at `0x72C`. Verify `024B5B20` ok (100 cases, seed 1).
- `AreaTask::setupMapActorAreaHook_1E6` (`0x024B5B84`) decompiled: current course file + area, stack bound box + `getAreaEntry`, MapActor `0x1E6` scan with bounds / `param_0 & 0xF == 1`, handler at `0xBD8` via `createMapActorAreaHookLayout`. `src/game/AreaTaskMapActor.cpp`; verify deferred.
- `Bg::getUnitCurrentCdFile` (`0x02685000`) decompiled: `CourseInfo::sInstance` (`0x101D18EC`) file byte at `+0x12`, then `getUnit`. Verify `02685000` ok (100 cases, seed 1). Phase 2b current-file tile lookup.
- `Bg::getUnit` (`0x02684F74`) decompiled: guest singleton at `0x101DAFC0`, nested `0x0268E970` / `0x02695900` via `decomp::call`. Verify `02684F74` ok (100 cases, seed 1). First verified `Bg` body in `src/map/Bg.cpp`; phase 2b grid unit lookup.
- `CourseDataFile::getNextGoto` (`0x02699BD8`) decompiled: NextGoto block walk on `id` (byte at `0x8`), signed entry-count guard. Verify `02699BD8` ok (100 cases, seed 1). Pairs with `getMapActor` for phase 2b lookups.
- `CourseDataFile::getMapActor` (`0x02699C08`) decompiled: MapActor block walk with optional resume cursor. Verify `02699C08` ok (100 cases, seed 1). Phase 2b lookups after in-place `parse`.
- `registerCourseArchiveFile` (`0x024BD4F8`) decompiled: `Pa0` prefix selects `unit/%s.szs`, otherwise the apply-flag byte selects `rdash://unit/%s.szs`, then ResMgr `0x029D34A8`.
  Verify `024BD4F8` ok (100 cases, seed 1).
  Soft-reload phase 2b registers archive member names before `loadRecordCourseFiles`.
- `CourseData::loadRecordCourseFiles` (`0x0269A244`) decompiled: four-slot guest `this+0x10` loop with `0x3B8` stride, `decomp::call` to `loadCourseBin` per index. Verify `0269A244` ok (100 cases, seed 1). Soft-reload phase 2b after pack load.
- `CourseDataFile::loadCourseBin` (`0x02699AD4`) decompiled: `course/course%d.bin` format, `getFileFromCourseArchiveRes`, optional `parse` via guest `decomp::call`. Verify `02699AD4` ok (100 cases, seed 1).
- `CourseDataFile::parse` (`0x0269972C`) decompiled for soft reload: block-table fill, MapActor lookup rebuild, apply-gate patch `decomp::call`s. Verify unit `course_data`; call log matches; first guest-memory diff under triage (`mem 8C90B68D` on seed 1).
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
