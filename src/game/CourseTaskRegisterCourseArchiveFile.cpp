#include <game/CourseTask.h>

extern "C" uint8_t vm_ld8(uint32_t ea);
extern "C" uint32_t vm_ld32(uint32_t ea);

namespace {

constexpr u32 kPa0Vtable = 0x100B703Cu;
constexpr u32 kPa0Text = 0x100B721Cu;
constexpr u32 kRdashUnitFormat = 0x100B7220u;
constexpr u32 kUnitFormat = 0x100B7234u;
constexpr u32 kFormatFixedString = 0x024C0EA4u;
constexpr u32 kSafeStringNop = 0x024C1018u;
constexpr u32 kResMgrInstance = 0x101E7D94u;
constexpr u32 kApplyFlagObject = 0x101E7D9Cu;
constexpr u32 kRegisterCourseFile = 0x029D34A8u;
constexpr u32 kLengthCap = 0x40000u;

u32 guest_word(u32 ea)
{
    return vm_ld32(ea);
}

u8 guest_byte(u32 ea)
{
    return vm_ld8(ea);
}

// The harness call log compares r3 and r4 at the call, before the mock return.
void note_call(u32 fn, u32 r3, u32 r4)
{
    decomp::set_guest_gpr(3, r3);
    decomp::set_guest_gpr(4, r4);
    decomp::call<void>(fn);
}

// strlen, except a walk past 0x40000 is reported as length 0.
u32 capped_length(u32 text)
{
    if (guest_byte(text) == 0)
        return 0;
    u32 count = 0;
    do
    {
        count++;
        if (count > kLengthCap)
            return 0;
        text++;
    } while (guest_byte(text) != 0);
    return count;
}

bool apply_flag_set()
{
    const u32 obj = guest_word(kApplyFlagObject);
    return guest_byte(obj + 0x11u) != 0;
}

bool prefix_at(u32 text, u32 prefix, u32 length)
{
    if (text == prefix)
        return true;
    for (u32 i = 0; i < length; i++)
    {
        const u8 left = guest_byte(text + i);
        const u8 right = guest_byte(prefix + i);
        if (left == 0)
            return right == 0;
        if (right == 0 || left != right)
            return false;
    }
    return true;
}

} // namespace

// Address: 0x024BD4F8
void registerCourseArchiveFile(GuestArchiveName* name)
{
    const u32 name_ea = static_cast<u32>(reinterpret_cast<uintptr_t>(name));
    const u32 frame = decomp::guest_gpr(1) - 0xB0u;
    u32 r4 = decomp::guest_gpr(4);

    const u32 name_vtable = guest_word(name_ea + 4u);
    const u32 name_method = guest_word(name_vtable + 0x14u);
    note_call(name_method, name_ea, r4);

    const u32 text = guest_word(name_ea);
    if (guest_byte(text) == 0)
        return;

    r4 = guest_byte(text);
    note_call(name_method, name_ea, r4);

    const u32 pa0_method = guest_word(kPa0Vtable + 0x14u);
    r4 = pa0_method;
    note_call(pa0_method, frame + 0x10u, r4);

    const u32 name_len = capped_length(text);
    const u32 prefix_len = capped_length(kPa0Text);
    const s32 last_offset = static_cast<s32>(name_len) - static_cast<s32>(prefix_len);

    bool rdash = false;
    if (last_offset < 0)
    {
        rdash = apply_flag_set();
    }
    else
    {
        bool matched = false;
        for (s32 offset = 0; offset <= last_offset; offset++)
        {
            const u32 sub = text + static_cast<u32>(offset);
            note_call(kSafeStringNop, frame + 8u, r4);
            note_call(pa0_method, frame + 8u, r4);
            r4 = pa0_method;
            note_call(pa0_method, frame + 0x10u, r4);

            if (!prefix_at(sub, kPa0Text, prefix_len))
                continue;

            matched = true;
            if (offset != 0)
                rdash = apply_flag_set();
            break;
        }
        if (!matched)
            rdash = apply_flag_set();
    }

    note_call(name_method, name_ea, r4);

    const u32 buffer = frame + (rdash ? 0x18u : 0x54u);
    const u32 format = rdash ? kRdashUnitFormat : kUnitFormat;
    note_call(kFormatFixedString, buffer, format);

    const u32 res_mgr = guest_word(kResMgrInstance);
    note_call(kRegisterCourseFile, res_mgr, name_ea);
}
