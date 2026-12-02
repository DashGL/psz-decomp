// FUN_0208362c - readable. matched: src/arm9/FUN_0208362c.c
/* Invoke AreaScene vtable slot 13 with the signed record byte and payload sub-object. */
#include <psz_gameplay_v2.h>

u32 AreaScene_DispatchSlot13(AreaSceneObj *scene_obj, AreaSceneDescHolder *desc_holder, AreaScenePayload *payload)
{
    s8 *desc_rec = desc_holder->record;
    return scene_obj->vtable->dispatch_c(scene_obj, desc_rec[0], payload->sub_obj);
}
