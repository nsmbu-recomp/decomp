#pragma once

#include <basis/seadTypes.h>

// Area-enter initializer for the guest manager at 0x101DAFAC. Sets the
// flag at this+0x30, loads actor/rail.szs and actor/obj_chikuwa_block.sarc,
// stores the matching ModelResource pointers at this+0x38 and this+0x34,
// then runs the follow-up setup at 0x0268BEE8 and 0x0268C8E4.
// AreaTask::prepare calls this on that singleton.
// Address: 0x0268CEE8
void sub_0268CEE8(void* self);

// Area-enter distant-view classifier for the guest manager at 0x101DAFAC.
// Lazily constructs seven static SafeStrings for Kumonaka, Kumonaka_Tate,
// KumoUe, Tika, Toride, Kumonaka_Arashi, and Picture_2, looks up
// DistantViewData id 0 on the current CourseInfo file, and writes 1 at
// this+0x3c when that name is in the first group, 2 when it is in the
// second group, or 0 otherwise. sub_0268CEE8 calls this after it stores
// the rail and chikuwa model resources.
// Address: 0x0268BEE8
void sub_0268BEE8(void* self);

// Area-enter slot builder for the guest manager at 0x101DAFAC. Walks the
// BgScrollMgr scroll bound in 16-pixel tiles on BG layers 0 through 2,
// counts units whose type is listed in the 0x1C-stride table at
// 0x101DABB8, stores that count at this+0x2c, and when the count is
// positive allocates a 0x38-byte slot array at this+0x28, resets each
// slot, and fills the first free slot for every match. Layer 1 and layer
// 2 lookups run only when BgUnitTableMgr has a bound archive for the
// current CourseInfo file. sub_0268CEE8 calls this after sub_0268BEE8.
// Address: 0x0268C8E4
void sub_0268C8E4(void* self);

// Fills one 0x38-byte rail/chikuwa slot. Stores the unit-table index, the
// scroll-relative tile, and the BG layer, places the slot from the
// BgScrollMgr origin plus the table offset at entry+0x04, writes a
// half-extent bound from the size at entry+0x10, and creates a G3d model
// from the chikuwa resource at manager+0x34 when the table kind is 0x1A
// or from the rail resource at manager+0x38 otherwise. Non-chikuwa
// models take Tev colors and a rail_mat tex SRT from the distant-view
// palette. sub_0268C8E4 calls this for the first free slot of each match.
// Address: 0x0268C298
void sub_0268C298(void* slot, u32 table_index, u32 col, u32 row, u32 layer);

// Reads the unit-table index stored as a halfword at slot+0, indexes the
// 0x1C-stride table at 0x101DABB8, and returns a pointer to the offset at
// entry+0x04. sub_0268C298 calls this on the slot when it places the model.
// Address: 0x0268C260
void* sub_0268C260(void* slot);

// Reads the unit-table index stored as a halfword at slot+0, indexes the
// 0x1C-stride table at 0x101DABB8, and returns a pointer to the size XY at
// entry+0x10. sub_0268C298 calls this on the slot when it writes the
// half-extent bounds.
// Address: 0x0268C27C
void* sub_0268C27C(void* slot);

// Constructs one 0x38-byte rail/chikuwa slot. A null this allocates that
// block from operator new at 0x029F1594 and returns null when the
// allocation fails. The 0xc-byte members at this+0xc, this+0x18, and
// this+0x24 have empty constructors, so a wrapping-null member address
// allocates 0xc bytes and discards the pointer. Returns the slot pointer.
// sub_0268C8E4 passes this as the element constructor to array new at
// 0x02AFA350. Nested operator new stays a guest call.
// Address: 0x0268DD30
void* sub_0268DD30(void* self);

// Resets one 0x38-byte rail/chikuwa slot. Writes the empty table index
// 0xFFFF at slot+0, zeros the tile halfwords at slot+0x02 and slot+0x04,
// clears the byte at slot+0x08, copies the default Vec3 at 0x105EA760
// into the position at slot+0x0c and the bound Vec3s at slot+0x18 and
// slot+0x24, and stores a null model pointer at slot+0x30. Leaves the
// layer byte at slot+0x06 and the kind word at slot+0x34 unchanged.
// sub_0268C8E4 calls this on each newly constructed slot before the fill
// walk.
// Address: 0x0268C88C
void sub_0268C88C(void* slot);

// Loads one archive into the ResMgr singleton at 0x101E7D94 under the
// given key. When ChallengeResCacheMgr at 0x101E7D54 exists and its
// cache-heap flag is set, that cache heap replaces the caller heap. If
// the key is already in the holder tree at this+0x14 the call returns
// true. Otherwise it loads the archive path, using the SZS decompressor
// at this+0x4428 when decompress is set, returns false when that load
// fails, and inserts a 0x40-byte ResHolder for the key. Area-enter
// sub_0268CEE8 calls this for actor/rail.szs and
// actor/obj_chikuwa_block.sarc. Nested loads, holder construction, tree
// find/insert, and OSBlockMove stay guest calls.
// Address: 0x029D34A8
bool sub_029D34A8(void* self, void* key, void* archive_path, void* heap, u32 decompress);

// Finds a node in the resource holder tree rooted at current whose
// SafeString key at node+0xc equals key. A null current returns null.
// Each step assures the search key and the node key, then walks left
// when the search key is smaller and right when it is larger. The tree
// argument is unused. ResMgr load-archive sub_029D34A8 calls this
// through tree_find_node with the tree at ResMgr+0x14, the current
// root, and the key. Nested key assure stays a guest virtual call.
// Address: 0x024F7944
void* sub_024F7944(void* tree, void* current, void* key);

// Inserts node into the resource holder tree rooted at current and
// returns the new subtree root. A null current becomes a red leaf.
// Otherwise the SafeString keys choose the left or right walk, or an
// equal key replaces the current node after its erase virtual. The
// walk then applies the left-leaning red-black rotations and color
// flip. ResMgr load-archive sub_029D34A8 calls this with the tree at
// ResMgr+0x14, the current root, and the new node, then stores the
// returned root. Nested key assure, erase, and the recursive walk
// stay guest calls.
// Address: 0x024F7A40
void* sub_024F7A40(void* tree, void* current, void* node);

// Registers a 12-byte static destructor chain node on the global list
// at 0x10607A2C. A node whose next pointer is already set, or that is
// already the list head, is left unchanged; otherwise the node is
// prepended by storing the old head at the node and writing the node
// as the new head. The rail and chikuwa area-enter path calls this
// after it writes a static SafeString.
// Address: 0x02AFA52C
void sub_02AFA52C(void* chain);

// Writes a 3x4 identity matrix at mtx and stores x, y, and z in the
// translation column. Reads the global 0.0 at 0x101E92E4 and 1.0 at
// 0x101E92EC. The rail/chikuwa slot fill sub_0268C298 calls this with
// the slot position.
// Address: 0x02AF9AD4
void sub_02AF9AD4(void* mtx, f32 x, f32 y, f32 z);

// Returns the cache heap pointer stored as a word at this+0xCC.
// The load-archive path sub_029D34A8 calls this on the ChallengeResCacheMgr
// singleton at 0x101E7D54 after the cache-heap enable flag is set, and
// substitutes that heap for the caller heap. Makes no nested calls.
// Address: 0x029C67F0
void* sub_029C67F0(void* self);

// Returns the cache-heap enable flag stored as a byte at this+0xD0.
// The load-archive path sub_029D34A8 calls this on the ChallengeResCacheMgr
// singleton at 0x101E7D54 and, when the flag is set, substitutes the
// cache heap for the caller heap. Makes no nested calls.
// Address: 0x029C6810
u8 sub_029C6810(void* self);

// Looks up a ScrollData record on a CourseDataFile by id. Reads the
// signed entry count at this+0x84 and, when it is positive, walks the
// 0x1C-stride block at this+0x0C, returning the first record whose
// halfword at +0x10 equals id, or null. Scroll-info create at
// 0x029A8318 calls this. Makes no nested calls.
// Address: 0x02699B78
void* sub_02699B78(void* self, u16 id);

// Formats text into the buffered SafeString at string. Spills the integer
// argument registers, builds a guest va_list whose next GPR index is 2,
// and calls formatV at 0x02A0F1CC. Returns the formatted length from that
// call. BgTex texture load and CourseData pack-name format call this.
// Nested formatV stays a guest call.
// Address: 0x02A0F1E4
s32 sub_02A0F1E4(void* string, const void* format);

// Formats text into the character buffer dst of capacity dst_size, using
// format and the guest va_list varg. Calls guest vsnprintf at 0x02AFB954.
// When that length is negative or at least dst_size, writes a terminating
// zero at dst[dst_size-1] and returns dst_size-1; otherwise returns the
// vsnprintf length. formatV at 0x02A0F1CC loads the SafeString buffer and
// buffer size and branches here. Nested vsnprintf stays a guest call.
// Address: 0x02A0F174
s32 sub_02A0F174(void* dst, s32 dst_size, const void* format, void* varg);

// Guest vsnprintf. Saves the callee-saved GPRs through 0x02AFF5F4, writes
// a two-word output state of cursor dst and remaining dst_size on the
// stack, and formats through 0x02AFB3C8 with the putc callback at
// 0x02AFB928. When remaining size is still positive, writes a terminating
// zero at the cursor. When remaining size is exhausted and dst_size is
// nonzero, writes that zero at dst[dst_size-1]. Restores the GPRs through
// 0x02AFF64C and returns the inner format length. formatV real entry
// sub_02A0F174 calls this. Nested GPR save/restore and the inner format
// stay guest calls.
// Address: 0x02AFB954
s32 sub_02AFB954(void* dst, s32 dst_size, const void* format, void* varg);

// Inner printf engine used by guest vsnprintf. Saves callee-saved GPRs
// through 0x02AFF5E0, walks format (substituting "(null)" when format is
// null), emits ordinary characters through the putc callback, and
// dispatches '%' conversions for flags, width, precision, length, and
// d/i/o/u/x/X/p/c/s/n plus a/e/f/g. Returns the number of characters
// produced. Guest vsnprintf sub_02AFB954 calls this with the putc
// callback at 0x02AFB928. Nested GPR save/restore, va_arg, and the
// integer, float, and string formatters stay guest calls.
// Address: 0x02AFB3C8
s32 sub_02AFB3C8(void* state, void* putc, const void* format, void* varg);

// Putc callback for guest vsnprintf. Takes a character and a two-word
// output state. When the remaining count at state+4 is <= 0, returns the
// character unchanged. Otherwise decrements that count, writes the low
// byte of the character through the cursor at state+0, advances the
// cursor, and returns the character masked to 8 bits. Guest vsnprintf
// sub_02AFB954 and inner format sub_02AFB3C8 call this. Makes no nested
// calls.
// Address: 0x02AFB928
s32 sub_02AFB928(s32 ch, void* state);

// Guest va_arg helper. Takes a va_list and a kind: 1 for a word, 2 for a
// long long, 3 for a double. Advances the list and returns the address of
// the next argument. For any other kind, returns the word stored in that
// slot. Inner format sub_02AFB3C8 calls this. Makes no nested calls.
// Address: 0x02AFF0A8
void* sub_02AFF0A8(void* varg, s32 kind);

// Formats value as decimal digits into a stack buffer through 0x02AFAF98,
// prefixes sign when it is nonzero, clears the hash flag at state+0x13,
// and emits the text through 0x02AFB000. Returns the emitted length.
// Inner format sub_02AFB3C8 calls this for %d, %i, and %u. Nested convert
// and emit stay guest calls.
// Address: 0x02AFB2C4
s32 sub_02AFB2C4(void* state, s32 value, s32 sign);
