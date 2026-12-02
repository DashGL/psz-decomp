// FUN_0208e8a8 - readable. matched: src/arm9/FUN_0208e8a8.c
/* Destroy a StageDoor's collider, visual resource, and bases, then free the object. */
#include <psz_net.h>

extern u8 g_StageDoorVtable0[];
extern u8 g_StageDoorVtable1[];
extern u8 g_StageDoorVtable2[];

StageDoor *StageDoor_Delete(StageDoor *door)
{
    void *collider_mgr;

    door->vtable = g_StageDoorVtable0;
    door->sub_vtable = g_StageDoorVtable1;
    door->door_vtable = g_StageDoorVtable2;
    collider_mgr = ColliderMgr_GetInstance();
    if (collider_mgr)
        ColliderMgr_Unregister(collider_mgr, door->collider_handle);
    StageDoorFx_ReleaseKind(door->desc->resource_id);
    StageSubObj_Dtor(&door->sub_vtable);
    StageObjBase_Dtor(door);
    psz_delete(door);
    return door;
}
