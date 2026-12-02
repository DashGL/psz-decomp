// FUN_0209b0e8 - readable. matched: src/arm9/FUN_0209b0e8.c
/* Allocate and construct a stage container object from its spawn descriptor. */
#include <psz_ui_v5.h>

StageContainerObj *StageContainerObj_Create(void *spawn_desc)
{
    StageContainerObj *obj = psz_new(STAGE_CONTAINER_ALLOC_BYTES);

    if (obj)
        obj = StageContainerObj_Ctor(obj, spawn_desc);
    return obj;
}
