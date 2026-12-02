// FUN_02079144 - readable. matched: src/arm9/FUN_02079144.c
/* Delete the global quest banner object if allocated and clear its global pointer. */
#include <psz_gameplay_v2.h>

void QuestBanner_DestroyGlobal(void)
{
    void *banner_ptr = g_QuestBannerGlobal;
    if (banner_ptr) {
        if (banner_ptr)
            psz_delete(banner_ptr);
        g_QuestBannerGlobal = 0;
    }
}
