// FUN_020878d4 - readable. matched: src/arm9/FUN_020878d4.c
/* Destruct a SaveActorObj: free work buffer, clear global slot entry if owned, and call base dtor. */
#include <psz_gameplay_v4.h>

SaveActorObj *SaveActorObj_Dtor(SaveActorObj *actor)
{
    s32 slot_idx;

    actor->vtable = g_SaveActorObjVtbl;
    if (actor->work_buf)
        psz_delete_array(actor->work_buf);
    slot_idx = actor->slot_index;
    if (g_SaveActorSlotTable[slot_idx] == actor)
        g_SaveActorSlotTable[slot_idx] = 0;
    actor->active_flag = 0;
    Gp4_SaveActorBaseDtor(actor);
    return actor;
}
