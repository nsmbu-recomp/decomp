#include <system/SaveMgr.h>

// Address: 0x029D714C
void SaveMgr::setLastFile(u8 file)
{
    const_cast<SaveData*>(mpSavedata)->header.last_file = file;
}

