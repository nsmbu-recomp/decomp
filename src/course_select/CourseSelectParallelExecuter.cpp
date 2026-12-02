#include <course_select/CourseSelectParallelExecuter.h>

namespace {

constexpr u32 kVtable = 0x10048B98u;

u32 scaledCount(u32 count)
{
    return (count << 2) & 0xFFFFFFFCu;
}

} // namespace

// Address: 0x02206634
CourseSelectParallelExecuter::CourseSelectParallelExecuter()
{
    u32 self = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    if (self == 0)
    {
        self = static_cast<u32>(reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x4024u)));
        if (self == 0)
            return;
    }

    decomp::be32(self + 0x4000u) = 0;
    decomp::be32(self + 0x4020u) = kVtable;

    u32 buffer = self + 0x4004u;
    if (buffer == 0)
    {
        buffer = static_cast<u32>(reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 0x18u)));
        if (buffer == 0)
            goto field_401c;
    }

    decomp::be32(buffer) = 0;
    decomp::be32(buffer + 4u) = 0;
    decomp::be32(buffer + 8u) = 0;
    decomp::call<void>(0x029F1E88u,
                       reinterpret_cast<void*>(static_cast<uintptr_t>(buffer)),
                       3u,
                       reinterpret_cast<void*>(static_cast<uintptr_t>(buffer + 0x0Cu)));

field_401c:
    u32 field = self + 0x401Cu;
    if (field == 0)
    {
        field = static_cast<u32>(reinterpret_cast<uintptr_t>(decomp::call<void*>(0x029F1594u, 4u)));
        if (field == 0)
            return;
    }

    decomp::be32(field) = 0;
}

// Address: 0x022066DC
CourseSelectParallelExecuter::~CourseSelectParallelExecuter()
{
    u32 self = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    if (self == 0)
        return;

    u32 flags = decomp::guest_gpr(4);
    u32 count = decomp::be32(self + 0x4004u);
    u32 buffer = decomp::be32(self + 0x400Cu);
    u32 scaled = scaledCount(count);
    u32 end = buffer + scaled;

    decomp::arg_u32(4, scaled);
    decomp::arg_u32(5, count);
    decomp::be32(self + 0x4020u) = kVtable;

    for (u32 cursor = buffer; cursor != end; cursor += 4u)
    {
        u32 item = decomp::be32(cursor);
        decomp::arg_u32(6, item);
        u32 object = decomp::be32(item);
        if (object == 0)
            continue;

        u32 vtbl = decomp::be32(object + 0x0Cu);
        u32 func = decomp::be32(vtbl + 0x44u);
        decomp::CallFrame frame = decomp::call_begin();
        decomp::arg_u32(0, object);
        decomp::arg_u32(1, 0);
        decomp::arg_u32(4, scaled);
        decomp::arg_u32(5, count);
        decomp::arg_u32(6, item);
        decomp::arg_u32(7, vtbl);
        decomp::call_end(frame, func);
    }

    if ((flags & 1u) != 0)
        decomp::call<void>(0x029F1748u, reinterpret_cast<void*>(static_cast<uintptr_t>(self)));
}
