#pragma once

#include <heap/seadDisposer.h>

class ItemMgr
{
    // Returns the ItemMgr singleton, constructing it on first use from heap.
    // Live guest slots: sInstance 0x101D2F80 and
    // SingletonDisposer_::sStaticDisposer 0x101D2F84. A null slot allocates
    // 0x10 bytes, constructs the disposer (vtable 0x100C0E50), then runs
    // ItemMgr::ItemMgr at 0x0251DDF8. AreaTask::prepare calls this.
    // createInstance()                             Address: 0x0251DE24
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D2F80
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x0251EACC
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D2F84
    // SingletonDisposer_::vtbl                     Address: 0x100C0E50
    SEAD_SINGLETON_DISPOSER(ItemMgr)

public:
    // Constructs the ItemMgr singleton. A null this allocates 0x10 bytes
    // through operator new; a live object is left unchanged.
    // Address: 0x0251DDF8
    ItemMgr();

    // Address: 0x0251DEA4
    s32 playerNumber();
};
