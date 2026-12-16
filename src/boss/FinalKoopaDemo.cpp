#include <boss/FinalKoopaDemo.h>

#include <boss/BossDemo.h>

// Address: 0x02091CE4
void FinalKoopaDemo::executeState_Ready()
{
    BossDemo::executeState_Ready();
}

// Address: 0x02091C80
bool FinalKoopaDemo::execute()
{
    // 02091C90–02091CB4: optional ambience; no branch that skips BossDemo::execute.
    // void* mgr = *(void**)0x101C63D4;
    // mgr->vtable[+0x4C]("SE_AMB_LAST_BATTLE" @ 0x10016A3C, arg 1);

    return BossDemo::execute();
}