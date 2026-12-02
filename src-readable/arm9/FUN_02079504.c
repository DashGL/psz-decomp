// FUN_02079504 - readable. matched: src/arm9/FUN_02079504.c
/* Store the raw HUD parameter value and compute its rounded fixed-point 0x1700-scaled copy. */
#include <psz_gameplay_v2.h>

void QuestHud_SetScaledParam(QuestHudParamObj *hud_obj, fx32 param_val)
{
    hud_obj->raw_value = param_val;
    hud_obj->scaled_value = GP2_FX_MUL_ROUND(hud_obj->raw_value, QUEST_HUD_PARAM_SCALE_FX);
}
