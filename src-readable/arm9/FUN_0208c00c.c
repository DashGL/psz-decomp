// FUN_0208c00c - readable. matched: src/arm9/FUN_0208c00c.c
/* Draw the battle HUD portal icon when the portal's state index is 0 or 1. */
#include <psz_net.h>

void StagePortal_DrawIcon(s32 *portal_words)
{
    StagePortalIcon icon;
    s32 battle_handle;
    s32 icon_kind;

    NET_ICON_ZERO(&icon);
    battle_handle = QuestSpriteCache_GetBattleHandle(QuestSpriteCache_GetInstance());
    icon_kind = portal_words[0x13];
    switch (icon_kind) {
    case 0:
    case 1:
        icon.icon_id = icon_kind;
        icon.pos_x = STAGE_PORTAL_ICON_X;
        icon.pos_y = STAGE_PORTAL_ICON_Y;
        Sprite_DrawIcon(&icon, battle_handle);
        break;
    }
}
