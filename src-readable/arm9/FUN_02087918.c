// FUN_02087918 - readable. matched: src/arm9/FUN_02087918.c
/* Deleting destructor for a SaveActorObj: free work buffer, clear slot table, base dtor, and delete. */
#include <psz_gameplay_v4.h>

SaveActorObj *SaveActorObj_Delete(SaveActorObj *actor)
{
    actor->vtable = g_SaveActorObjVtbl;
    if (actor->work_buf)
        psz_delete_array(actor->work_buf);
    if (g_SaveActorSlotTableAlt[actor->slot_index] == actor)
        g_SaveActorSlotTableAlt[actor->slot_index] = 0;
    actor->active_flag = 0;
    Gp4_SaveActorBaseDtor(actor);
    psz_delete(actor);
    return actor;
}
