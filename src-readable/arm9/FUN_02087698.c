// FUN_02087698 - readable. matched: src/arm9/FUN_02087698.c
/* Delete the SaveMgr singleton stored in slot 2 of the global save singleton table. */
#include <psz_gameplay_v4.h>

void SaveMgr_DestroySingleton(void)
{
    Gp4VtblObj *inst = g_SaveSingletonTbl.slots[2];

    if (inst) {
        if (inst) {
            if (inst)
                inst->vtable[1](inst);
            g_SaveSingletonTbl.slots[2] = 0;
        }
    }
}
