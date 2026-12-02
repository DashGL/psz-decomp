// FUN_020aea78 - readable. matched: src/arm9/FUN_020aea78.c
/* Return 1 when the interaction mode is zero and the quest session allows portal entry. */
#include <psz_ui_v2.h>

s32 ShopBannerObj_CanInteract(void *banner_obj, s32 interact_mode)
{
    if (interact_mode == 0 && QuestSession_CanTriggerPortal(SHOP_BANNER_PORTAL_TYPE) == 1)
        return 1;
    return 0;
}
