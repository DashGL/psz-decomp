// FUN_0207803c - readable. matched: src/arm9/FUN_0207803c.c
/* Build a type-38 quest banner HUD message from a 2-word payload and push it to the HUD queue. */
#include <psz_gameplay_v4.h>

void QuestHud_PostBannerMsg(QuestHudTarget *target, u32 *payload)
{
    QuestHudBannerMsg banner;

    banner.type = 0;
    banner.field_a = 0;
    banner.field_b = 0;
    banner.type = QUEST_HUD_MSG_BANNER;
    banner.x = payload[0];
    banner.y = payload[1];
    Gp4_HudQueuePushMsg(&banner, target->queue_id);
}
