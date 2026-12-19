#pragma once

#include <basis/seadTypes.h>

// Sets the calling thread's current heap and returns the previous heap.
// The first argument is unused. The body loads ThreadMgr from 0x101E80A0,
// reads the thread-pointer TLS key at +0x20, and calls OSGetThreadSpecific
// at 0x02B07738. The current-heap word at thread+0x6C is then replaced with
// the second argument. AreaTask::prepare and CourseTask::prepare call this
// as track_archive(HeapMgr at 0x101E8040, archive_or_previous_heap).
// Address: 0x02A0D584
void* sub_02A0D584(void* heap_mgr, void* heap);

// Returns the calling thread's current heap.
// The first argument is unused. The body loads ThreadMgr from 0x101E80A0,
// reads the thread-pointer TLS key at +0x20, and calls OSGetThreadSpecific
// at 0x02B07738. The current-heap word at thread+0x6C is then returned.
// Open named archive and load sized archive call this on HeapMgr at
// 0x101E8040 when the heap argument is null.
// Address: 0x02A0D554
void* sub_02A0D554(void* heap_mgr);

// Inserts a free-block header into the archive offset list at +0x94.
// The header is an offset from the list base at +0xA0. Nodes are walked
// from the first entry until a node offset greater than the header is
// found, or until the sentinel. The header plus the base is linked before
// that node, or before the sentinel, by 0x029F1A50. The count at +0x9C is
// incremented and 0x02A0A524 coalesces adjacent free blocks. Archive finish
// sub_02A0A6A8 calls this with the archive and a header pointer.
// Address: 0x02A0A5F8
void sub_02A0A5F8(void* archive, void* header);

// Coalesces adjacent free blocks on the archive offset list at +0x94.
// The first node offset is the list next pointer minus the base at +0xA0.
// An empty list returns immediately. Each node reads the extra word at
// offset+0xC and the size at offset+8, then the next link at
// offset+base+4. When the next offset is the sentinel the walk stops.
// When the current offset plus extra plus 0x10 plus size equals the next
// offset, the current size becomes size plus the next size, next extra,
// and 0x10, 0x029F1A70 unlinks next offset plus the list member offset at
// +0xC, the count at +0x9C is decremented, and the same node is retried.
// Otherwise the walk advances to the next offset. Archive free-block
// insert sub_02A0A5F8 calls this after it links a header.
// Address: 0x02A0A524
void sub_02A0A524(void* archive);

// Finishes a constructed archive. If the flag word at +0x8C has bit 0 set,
// the mutex at +0x50 is locked for the rest of the call. When the placement
// flag at +0x4C is 1, the 0x10-byte free header is archive+0xB4 unless that
// address wraps to zero; otherwise the header is the block pointer at +0x18.
// A non-null header is cleared and given the remaining size (block size at
// +0x1C minus 0xC4) at +8, then 0x02A0A5F8 inserts it into the archive free
// list. A null header still stores that remaining size at address 8 and
// calls 0x02A0A5F8 with a null header. The mutex is unlocked before return.
// Open named archive reaches this through the thunk at 0x02A0A7A8.
// Address: 0x02A0A6A8
void sub_02A0A6A8(void* archive);

// Tail thunk for archive finish. Forwards the archive pointer to
// sub_02A0A6A8.
// Address: 0x02A0A7A8
void sub_02A0A7A8(void* archive);

// Inserts a doubly-linked list node immediately before another node.
// The previous link of the before-node is saved, that previous link is
// replaced with the new node, the new node's next is set to the
// before-node, and the new node's previous is set to the saved previous.
// When the saved previous is non-null, its next is set to the new node.
// Archive free-block insert sub_02A0A5F8 and heap child push-back
// sub_02A0CCD8 call this.
// Address: 0x029F1A50
void sub_029F1A50(void* before, void* node);
