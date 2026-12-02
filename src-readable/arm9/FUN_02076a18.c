// FUN_02076a18 - readable. matched: src/arm9/FUN_02076a18.c
/* Stop and invalidate a field switch's ambient sound handle if its descriptor enables audio. */
#include <psz_gameplay_v4.h>

void FieldSwitchObj_ReleaseSound(FieldSwitchObj *sw)
{
    FieldSwitchDesc *desc = sw->desc;

    if (desc->has_sound == FIELD_SWITCH_HAS_SOUND) {
        void *sound_mgr = Gp4_GetFieldSoundMgr();
        if (sound_mgr) {
            Gp4_StopFieldSound(sound_mgr, sw->sound_handle);
            sw->sound_handle = FIELD_SOUND_HANDLE_NONE;
        }
    }
}
