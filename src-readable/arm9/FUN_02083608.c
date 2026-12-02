// FUN_02083608 - readable. matched: src/arm9/FUN_02083608.c
/* Invoke AreaScene vtable slot 11 with the signed record byte from desc_holder. */
#include <psz_gameplay_v2.h>

u32 AreaScene_DispatchSlot11(AreaSceneObj *scene_obj, AreaSceneDescHolder *desc_holder)
{
    s8 *desc_rec = desc_holder->record;
    return scene_obj->vtable->dispatch_a(scene_obj, desc_rec[0]);
}
