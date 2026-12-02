// FUN_020a9488 - readable. matched: src/arm9/FUN_020a9488.c
/* Copy the current area key and return 1 when the area is not a city variant. */
#include <psz_ui_v2.h>

s32 FieldStatus_IsLocalAreaIdle(void)
{
    FieldAreaKeyBuf area_key;
    s32 is_idle = 0;

    AreaMgr_GetAreaKey(&area_key, g_AreaMgrPtr);
    if (!AreaKey_GetCityVariant(&area_key, 0))
        is_idle = 1;
    return is_idle;
}
