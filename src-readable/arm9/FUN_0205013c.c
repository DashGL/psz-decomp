// FUN_0205013c - readable. matched: src/arm9/FUN_0205013c.c
// Destroys a StageObjectBank by unloading its archives and returning self.

#include <psz_object.h>

StageObjectBank *StageObjectBank_Dtor(StageObjectBank *bank) {
    StageObjectBank_Unload(bank);
    return bank;
}
