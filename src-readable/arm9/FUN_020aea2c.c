// FUN_020aea2c - readable. matched: src/arm9/FUN_020aea2c.c
/* Update base stage prop state and trigger the voice/SE ID for the active difficulty mode. */
#include <psz_shop_ui.h>

void ShopProp_UpdateVoiceMode(void *prop)
{
    StageObjBase_Update(prop);
    switch (g_ShopDifficultyState.mode) {
    case SHOP_VOICE_MODE_NORMAL:
        ShopProp_PlayVoice(prop, SHOP_VOICE_ID_NORMAL);
        break;
    case SHOP_VOICE_MODE_HARD:
        ShopProp_PlayVoice(prop, SHOP_VOICE_ID_HARD);
        break;
    case SHOP_VOICE_MODE_SUPER:
        ShopProp_PlayVoice(prop, SHOP_VOICE_ID_SUPER);
        break;
    }
}
