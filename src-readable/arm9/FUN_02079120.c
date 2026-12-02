// FUN_02079120 - readable. matched: src/arm9/FUN_02079120.c
/* Lazily allocate the global QuestBanner object and initialize its state field to zero. */
#include <psz_gameplay_v3.h>

void QuestBanner_CreateGlobal(void)
{
    if (!g_QuestBanner) {
        QuestBannerObj *banner = psz_new(sizeof(QuestBannerObj));
        if (banner)
            banner->state = 0;
        g_QuestBanner = banner;
    }
}
