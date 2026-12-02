// FUN_0209f3d0 - readable. matched: src/arm9/FUN_0209f3d0.c
/* Toggle the disabled flag bit on a FieldEffectObj and ensure or release its resource accordingly. */
#include <psz_net_ext.h>

void FieldEffectObj_SetEnabled(FieldEffectObjExt *effect_obj, s32 enabled)
{
    if (enabled) {
        effect_obj->effect_flags &= ~FIELD_EFFECT_FLAG_DISABLED;
        FieldEffectObj_EnsureResource(effect_obj);
    } else {
        effect_obj->effect_flags |= FIELD_EFFECT_FLAG_DISABLED;
        FieldEffectObj_ReleaseResource(effect_obj);
    }
}
