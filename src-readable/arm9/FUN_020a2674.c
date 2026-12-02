// FUN_020a2674 - readable. matched: src/arm9/FUN_020a2674.c
/* Draw a party member's minimap status icon and flag overlays on the main and sub HUD sprite sheets. */
#include <psz_ui_v6.h>

void PartyMinimap_DrawMemberOverlays(void *owner, MinimapMemberRec *member, MinimapStatusRec *status, UiSpriteDesc *sprite_desc, s32 grid_row)
{
    void *main_sheet = UiV6_GetHudMainSheet(UiV6_GetHudDisplayMgr());
    void *sub_sheet = UiV6_GetHudSubSheet(UiV6_GetHudDisplayMgr());
    s32 member_state = UiV6_SceneQueryMemberState(g_FieldActiveSceneCtx, status->member_id);

    UiV6_HudRenderBegin();
    if (member_state) {
        UiV6_CopyVec2Fx(&sprite_desc->pos_x, g_PartyMinimapOrigin);
        if (member_state == 1) {
            sprite_desc->sprite_id = MINIMAP_ICON_LEADER;
            sprite_desc->pos_x += MINIMAP_CELL_STEP * member->grid_col + MINIMAP_LEADER_OFFSET;
            sprite_desc->pos_y += MINIMAP_CELL_STEP * grid_row + MINIMAP_LEADER_OFFSET;
            UiV6_DrawSpriteOverlay(sprite_desc, main_sheet);
        } else {
            sprite_desc->sprite_id = MINIMAP_ICON_MEMBER;
            sprite_desc->pos_x += MINIMAP_CELL_STEP * member->grid_col + MINIMAP_MEMBER_OFFSET;
            sprite_desc->pos_y += MINIMAP_CELL_STEP * grid_row + MINIMAP_MEMBER_OFFSET;
            UiV6_DrawSpriteOverlay(sprite_desc, sub_sheet);
        }
    }
    if (status->status_flags & MINIMAP_FLAG_BIT_A) {
        UiV6_CopyVec2Fx(&sprite_desc->pos_x, g_PartyMinimapOrigin);
        sprite_desc->sprite_id = MINIMAP_ICON_FLAG_A;
        sprite_desc->pos_x += MINIMAP_CELL_STEP * member->grid_col + MINIMAP_MEMBER_OFFSET;
        sprite_desc->pos_y += MINIMAP_CELL_STEP * grid_row + MINIMAP_MEMBER_OFFSET;
        UiV6_DrawSpriteOverlay(sprite_desc, sub_sheet);
    }
    if (status->status_flags & MINIMAP_FLAG_BIT_B) {
        UiV6_CopyVec2Fx(&sprite_desc->pos_x, g_PartyMinimapOrigin);
        sprite_desc->sprite_id = MINIMAP_ICON_FLAG_B;
        sprite_desc->pos_x += MINIMAP_CELL_STEP * member->grid_col + MINIMAP_MEMBER_OFFSET;
        sprite_desc->pos_y += MINIMAP_CELL_STEP * grid_row + MINIMAP_MEMBER_OFFSET;
        UiV6_DrawSpriteOverlay(sprite_desc, sub_sheet);
    }
    UiV6_HudRenderEnd();
}
