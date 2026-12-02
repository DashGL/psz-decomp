// FUN_0209f2d0 - readable. matched: src/arm9/FUN_0209f2d0.c
/* Copy up to 63 characters of a field-effect name when src_name is non-null. */
#include <psz_world_fx.h>

void FieldEffectMgr_CopyName(char *dst_name, const char *src_name)
{
    if (src_name)
        crt_strncpy(dst_name, src_name, FIELD_EFFECT_NAME_MAX_LEN);
}
