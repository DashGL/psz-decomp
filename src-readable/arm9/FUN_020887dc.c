// FUN_020887dc - readable. matched: src/arm9/FUN_020887dc.c
/* Destroy the stage ambient prop, stopping its sound handle, releasing tracks, and freeing memory. */
#include <psz_ui_v4.h>

StageAmbientProp *StageAmbientProp_Delete(StageAmbientProp *prop)
{
    void *sound_mgr;

    prop->vtable = g_StageAmbientPropVtable;
    sound_mgr = StageSoundMgr_Get();
    if (sound_mgr) {
        StageSoundMgr_Stop(sound_mgr, prop->sound_handle);
        prop->sound_handle = STAGE_PROP_SOUND_NONE;
    }
    StageAnim_Release(prop->track_d);
    StageAnim_Release(prop->track_c);
    StageAnim_Release(prop->track_b);
    StageAnim_Release(prop->track_a);
    StageObj_Dtor(prop);
    psz_delete(prop);
    return prop;
}
