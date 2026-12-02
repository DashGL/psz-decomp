// FUN_02083640 - readable. matched: src/arm9/FUN_02083640.c
/* Invoke AreaScene vtable slot 14 with the signed record byte and payload sub-object. */
#include <psz_gameplay_v2.h>

u32 AreaScene_DispatchSlot14(AreaSceneObj *scene_obj, AreaSceneDescHolder *desc_holder, AreaScenePayload *payload)
{
    s8 *desc_rec = desc_holder->record;
    return scene_obj->vtable->dispatch_d(scene_obj, desc_rec[0], payload->sub_obj);
}
