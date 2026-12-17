#include <map/BgUnitGrid.h>

namespace {

constexpr u32 kCourseTaskInstanceEa = 0x101D15F0u;
constexpr u32 kCourseTaskPlayerModeOff = 0x280u;
constexpr u32 kCourseTaskApplyGateOff = 0x284u;

constexpr u32 kApplyOffStreamIndex = 0xC08u;
constexpr u32 kApplyOffWalkMode = 0xC06u;
constexpr u32 kApplyOffCursorCol = 0xC0Cu;
constexpr u32 kApplyOffCursorRow = 0xC0Eu;
constexpr u32 kApplyOffBlockIndex = 0xC0Au;
constexpr u32 kApplyOffPendingUnit = 0xC10u;
constexpr u32 kApplyOffFlatFile = 0xC20u;
constexpr u32 kApplyOffCellSubOffset = 0xC1Eu;

constexpr u32 kGridLayerOff = 0x2418u;
constexpr u32 kGridBlockRootSlots = 0x101u;

constexpr u32 kBgUnitTableMgrEa = 0x101DAFC0u;

constexpr u32 kLayeredMixStatePtrEa = 0x101F806Cu;
constexpr u32 kLayeredMixStepFn = 0x02A13780u;
constexpr u32 kRemapUnitProbeFn = 0x0268ED74u;
constexpr u32 kRemapIndexToUnitFn = 0x0268ED60u;
constexpr u32 kLoadFlatUnitFn = 0x0268E99Cu;
constexpr u32 kLookupRefreshNibbleFn = 0x02695984u;
constexpr u32 kEncodeUnitCodeFn = 0x026953B0u;

constexpr u32 kCommitStackFrame = 0x18u;

constexpr u16 kUnitLayeredA = 0x1Cu;
constexpr u16 kUnitLayeredB = 0x1Eu;
constexpr u16 kUnitLayeredC = 0x2Eu;

constexpr u16 kLayeredProbeNoNeighbor = 0xFFFFu;
constexpr u16 kLayeredProbeColRightSkip = 0x3FFu;
constexpr u16 kLayeredProbeRowDownSkip = 0x1FFu;

u16 applyCtxHalf(const void* apply_ctx, u32 offset)
{
    return decomp::be16(reinterpret_cast<uintptr_t>(apply_ctx) + offset);
}

void writeApplyHalf(void* apply_ctx, u32 offset, u16 value)
{
    decomp::be16(reinterpret_cast<uintptr_t>(apply_ctx) + offset) = value;
}

bool layeredSpecialUnitAllowsWrite(u16 pending_unit, uintptr_t course_task_ea)
{
    const u32 player_mode = decomp::be32(course_task_ea + kCourseTaskPlayerModeOff);

    if (pending_unit == kUnitLayeredA)
        return player_mode == 2u || player_mode == 3u;

    if (pending_unit == kUnitLayeredB || pending_unit == kUnitLayeredC)
    {
        if (player_mode == 3u)
            return false;
        return *reinterpret_cast<const u8*>(course_task_ea + kCourseTaskApplyGateOff) == 0u;
    }

    return true;
}

bool isLayeredSpecialUnit(u16 pending_unit)
{
    return pending_unit == kUnitLayeredA || pending_unit == kUnitLayeredB ||
           pending_unit == kUnitLayeredC;
}

u32 ppc_mask(unsigned mb, unsigned me)
{
    const u32 mb32 = 0xFFFFFFFFu >> (mb & 31u);
    const u32 me32 = 0xFFFFFFFFu << (31u - (me & 31u));
    return mb32 & me32;
}

u32 ppc_rlwinm(u32 value, unsigned shift, unsigned mb, unsigned me)
{
    shift &= 31u;
    const u32 rotated = (value << shift) | (value >> (32u - shift));
    return rotated & ppc_mask(mb, me);
}

u32 layeredPrecommitAction_(u16 walk_mode, u16 stream_index)
{
    if (walk_mode < 1u)
        return 0u;

    if (walk_mode == 1u)
    {
        if (stream_index < 3u)
            return 0u;
        return 1u;
    }

    if (walk_mode < 3u)
    {
        if (stream_index < 3u)
            return 0u;
        return 2u;
    }

    if (walk_mode == 3u)
    {
        if (stream_index < 5u)
        {
            if (stream_index < 3u)
                return 0u;
            return 1u;
        }
        return 3u;
    }

    return 0u;
}

void addPendingStreamMix_(void* apply_ctx)
{
    const u16 stream_index = applyCtxHalf(apply_ctx, kApplyOffStreamIndex);
    const uintptr_t mix_state_ea =
        static_cast<uintptr_t>(decomp::be32(kLayeredMixStatePtrEa));
    const u32 mix_word = decomp::call<u32>(kLayeredMixStepFn, mix_state_ea);
    const u32 mix_high = static_cast<u32>(
        (static_cast<u64>(mix_word) * static_cast<u32>(stream_index)) >> 32u);
    u16 pending = applyCtxHalf(apply_ctx, kApplyOffPendingUnit);
    pending = static_cast<u16>(pending + mix_high);
    writeApplyHalf(apply_ctx, kApplyOffPendingUnit, pending);
}

u16 unitTableHalfwordIndex_(u16 tile_x, u16 tile_y)
{
    const u32 x = static_cast<u32>(tile_x);
    const u32 y = static_cast<u32>(tile_y);
    u32 part_x = ppc_rlwinm(x, 24u, 26u, 31u);
    part_x <<= 4u;
    const u32 y_hi = ppc_rlwinm(y, 24u, 28u, 31u);
    u32 index = ppc_rlwinm(y_hi, 10u, 16u, 21u);
    index += part_x;
    index += ppc_rlwinm(y, 28u, 28u, 31u);
    return static_cast<u16>(index);
}

} // namespace

// Address: 0x02697EF4
void BgUnitGrid::probeLayeredNeighborCol_(void* grid, void* apply_ctx)
{
    u16 neighbor_left = kLayeredProbeNoNeighbor;
    u16 neighbor_right = kLayeredProbeNoNeighbor;

    const u16 col = applyCtxHalf(apply_ctx, kApplyOffCursorCol);
    const u16 row = applyCtxHalf(apply_ctx, kApplyOffCursorRow);
    const u16 tile_y =
        static_cast<u16>(ppc_rlwinm(static_cast<u32>(row), 4u, 16u, 27u));

    bool probe_right = true;
    if (col != 0u)
    {
        const u16 tile_x_left = static_cast<u16>(
            ((static_cast<u32>(col) << 4u) - 16u) & 0xFFFFu);
        u16* const left_ptr = getUnitPtr(grid, tile_x_left, tile_y, nullptr);
        if (left_ptr != nullptr)
        {
            neighbor_left =
                decomp::be16(reinterpret_cast<uintptr_t>(left_ptr));
        }

        if (col >= kLayeredProbeColRightSkip)
            probe_right = false;
    }

    if (probe_right)
    {
        const u16 tile_x_right = static_cast<u16>(
            ((static_cast<u32>(col) << 4u) + 16u) & 0xFFFFu);
        u16* const right_ptr = getUnitPtr(grid, tile_x_right, tile_y, nullptr);
        if (right_ptr != nullptr)
        {
            neighbor_right =
                decomp::be16(reinterpret_cast<uintptr_t>(right_ptr));
        }
    }
    const u16 stream_index = applyCtxHalf(apply_ctx, kApplyOffStreamIndex);
    const uintptr_t mix_state_ea =
        static_cast<uintptr_t>(decomp::be32(kLayeredMixStatePtrEa));

    for (;;)
    {
        const u32 mix_word = decomp::call<u32>(kLayeredMixStepFn, mix_state_ea);
        const u32 mix_high = static_cast<u32>(
            (static_cast<u64>(mix_word) * static_cast<u32>(stream_index)) >> 32u);
        u16 pending = applyCtxHalf(apply_ctx, kApplyOffPendingUnit);
        pending =
            static_cast<u16>((static_cast<u32>(pending) + mix_high) & 0xFFFFu);

        if (pending == neighbor_left)
            continue;
        if (pending == neighbor_right)
            continue;

        writeApplyHalf(apply_ctx, kApplyOffPendingUnit, pending);
        return;
    }
}

// Address: 0x02697FF0
void BgUnitGrid::probeLayeredNeighborRow_(void* grid, void* apply_ctx)
{
    u16 neighbor_up = kLayeredProbeNoNeighbor;
    u16 neighbor_down = kLayeredProbeNoNeighbor;

    const u16 col = applyCtxHalf(apply_ctx, kApplyOffCursorCol);
    const u16 row = applyCtxHalf(apply_ctx, kApplyOffCursorRow);
    const u16 tile_x =
        static_cast<u16>(ppc_rlwinm(static_cast<u32>(col), 4u, 16u, 27u));

    bool probe_down = true;
    if (row != 0u)
    {
        const u16 tile_y_up = static_cast<u16>(
            ((static_cast<u32>(row) << 4u) - 16u) & 0xFFFFu);
        u16* const up_ptr = getUnitPtr(grid, tile_x, tile_y_up, nullptr);
        if (up_ptr != nullptr)
        {
            neighbor_up = decomp::be16(reinterpret_cast<uintptr_t>(up_ptr));
        }

        if (row >= kLayeredProbeRowDownSkip)
            probe_down = false;
    }

    if (probe_down)
    {
        const u16 tile_y_down = static_cast<u16>(
            ((static_cast<u32>(row) << 4u) + 16u) & 0xFFFFu);
        u16* const down_ptr = getUnitPtr(grid, tile_x, tile_y_down, nullptr);
        if (down_ptr != nullptr)
        {
            neighbor_down =
                decomp::be16(reinterpret_cast<uintptr_t>(down_ptr));
        }
    }
    const u16 stream_index = applyCtxHalf(apply_ctx, kApplyOffStreamIndex);
    const uintptr_t mix_state_ea =
        static_cast<uintptr_t>(decomp::be32(kLayeredMixStatePtrEa));

    for (;;)
    {
        const u32 mix_word = decomp::call<u32>(kLayeredMixStepFn, mix_state_ea);
        const u32 mix_high = static_cast<u32>(
            (static_cast<u64>(mix_word) * static_cast<u32>(stream_index)) >> 32u);
        u16 pending = applyCtxHalf(apply_ctx, kApplyOffPendingUnit);
        pending =
            static_cast<u16>((static_cast<u32>(pending) + mix_high) & 0xFFFFu);

        if (pending == neighbor_up)
            continue;
        if (pending == neighbor_down)
            continue;

        writeApplyHalf(apply_ctx, kApplyOffPendingUnit, pending);
        return;
    }
}

// Address: 0x026980EC
void BgUnitGrid::probeLayeredNeighborBoth_(void* grid, void* apply_ctx)
{
    u16 neighbor_up = kLayeredProbeNoNeighbor;
    u16 neighbor_down = kLayeredProbeNoNeighbor;
    u16 neighbor_left = kLayeredProbeNoNeighbor;
    u16 neighbor_right = kLayeredProbeNoNeighbor;

    const u16 col = applyCtxHalf(apply_ctx, kApplyOffCursorCol);
    const u16 row = applyCtxHalf(apply_ctx, kApplyOffCursorRow);
    const u16 tile_x =
        static_cast<u16>(ppc_rlwinm(static_cast<u32>(col), 4u, 16u, 27u));
    const u16 tile_y =
        static_cast<u16>(ppc_rlwinm(static_cast<u32>(row), 4u, 16u, 27u));

    u16 compare_right = neighbor_right;

    const auto finishMixLoop = [&]() {
        const u16 stream_index = applyCtxHalf(apply_ctx, kApplyOffStreamIndex);
        const uintptr_t mix_state_ea =
            static_cast<uintptr_t>(decomp::be32(kLayeredMixStatePtrEa));

        for (;;)
        {
            const u32 mix_word =
                decomp::call<u32>(kLayeredMixStepFn, mix_state_ea);
            const u32 mix_high = static_cast<u32>(
                (static_cast<u64>(mix_word) * static_cast<u32>(stream_index)) >>
                32u);
            u16 pending = applyCtxHalf(apply_ctx, kApplyOffPendingUnit);
            pending =
                static_cast<u16>((static_cast<u32>(pending) + mix_high) & 0xFFFFu);

            if (pending == neighbor_up)
                continue;
            if (pending == neighbor_down)
                continue;
            if (pending == neighbor_left)
                continue;
            if (pending == compare_right)
                continue;

            writeApplyHalf(apply_ctx, kApplyOffPendingUnit, pending);
            return;
        }
    };

    const auto probeHorizontalColNonZero = [&]() {
        u16* const left_ptr = getUnitPtr(
            grid,
            static_cast<u16>(
                ((static_cast<u32>(col) << 4u) - 16u) & 0xFFFFu),
            tile_y,
            nullptr);
        if (left_ptr == nullptr)
        {
            if (col < kLayeredProbeColRightSkip)
            {
                u16* const right_ptr = getUnitPtr(
                    grid,
                    static_cast<u16>(
                        ((static_cast<u32>(col) << 4u) + 16u) & 0xFFFFu),
                    tile_y,
                    nullptr);
                if (right_ptr != nullptr)
                {
                    compare_right =
                        decomp::be16(reinterpret_cast<uintptr_t>(right_ptr));
                }
            }
        }
        else
        {
            neighbor_left =
                decomp::be16(reinterpret_cast<uintptr_t>(left_ptr));
            if (col < kLayeredProbeColRightSkip)
            {
                u16* const right_ptr = getUnitPtr(
                    grid,
                    static_cast<u16>(
                        ((static_cast<u32>(col) << 4u) + 16u) & 0xFFFFu),
                    tile_y,
                    nullptr);
                if (right_ptr != nullptr)
                {
                    compare_right =
                        decomp::be16(reinterpret_cast<uintptr_t>(right_ptr));
                }
            }
        }

        finishMixLoop();
    };

    const auto probeColZeroRight = [&]() {
        u16* const right_ptr = getUnitPtr(
            grid,
            static_cast<u16>(((static_cast<u32>(col) << 4u) + 16u) & 0xFFFFu),
            tile_y,
            nullptr);
        if (right_ptr != nullptr)
        {
            compare_right =
                decomp::be16(reinterpret_cast<uintptr_t>(right_ptr));
        }

        finishMixLoop();
    };

    const bool skip_down_probe = row != 0u && row < kLayeredProbeRowDownSkip;

    if (row != 0u)
    {
        u16* const up_ptr = getUnitPtr(
            grid,
            tile_x,
            static_cast<u16>(((static_cast<u32>(row) << 4u) - 16u) & 0xFFFFu),
            nullptr);
        if (up_ptr != nullptr)
        {
            neighbor_up = decomp::be16(reinterpret_cast<uintptr_t>(up_ptr));
        }

        if (skip_down_probe)
        {
            if (col != 0u)
                probeHorizontalColNonZero();
            else
                probeColZeroRight();
            return;
        }
    }

    u16* const down_ptr = getUnitPtr(
        grid,
        tile_x,
        static_cast<u16>(((static_cast<u32>(row) << 4u) + 16u) & 0xFFFFu),
        nullptr);
    if (down_ptr != nullptr)
    {
        neighbor_down = decomp::be16(reinterpret_cast<uintptr_t>(down_ptr));
    }

    if (col != 0u)
        probeHorizontalColNonZero();
    else
        probeColZeroRight();
}

// Address: 0x026982D0
void BgUnitGrid::precommitLayeredApply_(void* grid, void* apply_ctx)
{
    const u16 walk_mode = applyCtxHalf(apply_ctx, kApplyOffWalkMode);
    const u16 stream_index = applyCtxHalf(apply_ctx, kApplyOffStreamIndex);
    const u32 action = layeredPrecommitAction_(walk_mode, stream_index);

    if (action == 1u)
        probeLayeredNeighborCol_(grid, apply_ctx);
    else if (action == 2u)
        probeLayeredNeighborRow_(grid, apply_ctx);
    else if (action == 3u)
        probeLayeredNeighborBoth_(grid, apply_ctx);
    else
        addPendingStreamMix_(apply_ctx);
}

// Address: 0x02695AC4
void BgUnitGrid::rewriteLayeredPendingUnit_(
    void* grid, void* apply_ctx, u32 remap_index)
{
    const u16 col = applyCtxHalf(apply_ctx, kApplyOffCursorCol);
    const u16 row = applyCtxHalf(apply_ctx, kApplyOffCursorRow);
    const u16 table_index = unitTableHalfwordIndex_(col, row);

    const u32 layer =
        decomp::be32(reinterpret_cast<uintptr_t>(grid) + kGridLayerOff);
    void* const mgr =
        reinterpret_cast<void*>(static_cast<uintptr_t>(decomp::be32(kBgUnitTableMgrEa)));
    const u32 flat_file = static_cast<u32>(applyCtxHalf(apply_ctx, kApplyOffFlatFile));

    const u16 flat_half = decomp::call<u16>(
        kLoadFlatUnitFn,
        mgr,
        flat_file,
        static_cast<u32>(table_index),
        layer);

    const u32 nibble_key = ppc_rlwinm(static_cast<u32>(col), 28u, 28u, 31u);
    const u16 nibble_half = decomp::call<u16>(kLookupRefreshNibbleFn, nibble_key);

    if ((flat_half & nibble_half) == 0u)
        return;

    const u16 remap_unit = decomp::call<u16>(kRemapIndexToUnitFn, remap_index);
    const u16 encoded =
        decomp::call<u16>(kEncodeUnitCodeFn, static_cast<u32>(remap_unit));
    writeApplyHalf(apply_ctx, kApplyOffPendingUnit, encoded);
}

// Address: 0x02698454
void BgUnitGrid::commitApplyUnitHalfword_(
    void* grid, void* apply_ctx, u32 layered_commit)
{
    if (layered_commit != 0u)
    {
        if (applyCtxHalf(apply_ctx, kApplyOffStreamIndex) != 0u)
            precommitLayeredApply_(grid, apply_ctx);
    }

    const u32 remap_scratch_ea = decomp::guest_gpr(1) - kCommitStackFrame + 8u;
    decomp::be16(remap_scratch_ea) = 0;

    const u16 probe_unit = applyCtxHalf(apply_ctx, kApplyOffPendingUnit);
    const u32 had_remap = decomp::call<u32>(
        kRemapUnitProbeFn, static_cast<u32>(probe_unit), remap_scratch_ea);
    if (had_remap != 0u)
    {
        const u16 remap_index = decomp::be16(remap_scratch_ea);
        rewriteLayeredPendingUnit_(grid, apply_ctx, static_cast<u32>(remap_index));
    }

    u16 pending_unit = applyCtxHalf(apply_ctx, kApplyOffPendingUnit);

    const u16 block_index = applyCtxHalf(apply_ctx, kApplyOffBlockIndex);
    uintptr_t block_slot_ea = reinterpret_cast<uintptr_t>(grid);
    if (block_index < kGridBlockRootSlots)
        block_slot_ea += static_cast<u32>(block_index) * 4u;

    u8* const block_buffer = reinterpret_cast<u8*>(
        static_cast<uintptr_t>(decomp::be32(block_slot_ea)));

    const uintptr_t course_task_ea =
        static_cast<uintptr_t>(decomp::be32(kCourseTaskInstanceEa));

    if (isLayeredSpecialUnit(pending_unit))
    {
        if (!layeredSpecialUnitAllowsWrite(pending_unit, course_task_ea))
        {
            writeApplyHalf(apply_ctx, kApplyOffPendingUnit, 0);
            return;
        }
    }
    else if (pending_unit == 0u)
    {
        return;
    }

    const u16 sub_cell = applyCtxHalf(apply_ctx, kApplyOffCellSubOffset);
    decomp::be16(
        reinterpret_cast<uintptr_t>(block_buffer) + static_cast<u32>(sub_cell) * 2u) =
        pending_unit;
}