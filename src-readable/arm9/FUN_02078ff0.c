// FUN_02078ff0 - readable. matched: src/arm9/FUN_02078ff0.c
/* Set quest banner visibility and synchronize the underlying model's visible flag bit. */
#include <psz_quest_data.h>

void QuestBanner_SetVisible(QuestBanner *banner, int visible)
{
    QuestBannerModel *model;

    banner->enabled = visible;
    model = banner->model;
    if (model) {
        if (banner->enabled && banner->mode == QUEST_BANNER_ACTIVE_MODE) {
            if (!QuestBanner_ModelIsVisible(model))
                model->flags |= QUEST_BANNER_VISIBLE_BIT;
        } else if (QuestBanner_ModelIsVisible(model))
            model->flags &= ~QUEST_BANNER_VISIBLE_BIT;
    }
}
