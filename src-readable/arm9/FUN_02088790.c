// FUN_02088790 - readable. matched: src/arm9/FUN_02088790.c
/* Stop the stage ambient prop's sound handle and release its four animation tracks and base object. */
#include <psz_ui_v4.h>

StageAmbientProp *StageAmbientProp_Dtor(StageAmbientProp *prop)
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
    return prop;
}
