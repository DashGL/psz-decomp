// FUN_02079044 - readable. matched: src/arm9/FUN_02079044.c
/* Update quest banner visibility, animation completion state, timeout auto-hide, and base object. */
#include <psz_quest_data.h>

void QuestBanner_Update(QuestBanner *banner)
{
    QuestBannerModel *model = banner->model;

    if (model) {
        if (banner->enabled && banner->mode == QUEST_BANNER_ACTIVE_MODE) {
            if (!QuestBanner_ModelIsVisible(model))
                model->flags |= QUEST_BANNER_VISIBLE_BIT;
        } else if (QuestBanner_ModelIsVisible(model))
            model->flags &= ~QUEST_BANNER_VISIBLE_BIT;
    }
    if (banner->anim_playing == 1 && !QuestBanner_IsAnimPlaying(banner))
        banner->anim_playing = 0;
    banner->timer++;
    if (banner->timer > QUEST_BANNER_TIMEOUT_FRAMES)
        QuestBanner_SetHidden(banner, 1);
    QuestBanner_BaseUpdate(banner);
}
