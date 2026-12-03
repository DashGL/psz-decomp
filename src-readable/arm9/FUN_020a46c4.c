// FUN_020a46c4 - readable. matched: src/arm9/FUN_020a46c4.c
/* Spawn a lobby party-preview character model in slot 0..3 with identity, pose, and animations. */
#include <psz_ui_v7.h>

void LobbyPreview_SpawnMember(LobbyPreviewMgr *mgr, s32 slot_idx, LobbyAppearanceRaw *appearance, u16 *identity_src)
{
    VecFx32 slot_pos;
    u16 slot_yaw;

    if (slot_idx < 0 || slot_idx >= LOBBY_PREVIEW_SLOTS)
        return;
    if (mgr->models[slot_idx])
        return;
    mgr->models[slot_idx] = LobbyChar_CreateModel(appearance, slot_idx, 1);
    LobbyPreview_GetSlotTransform(mgr, &slot_pos, &slot_yaw, slot_idx);
    NpcActor_SetPosition(mgr->models[slot_idx], &slot_pos);
    NpcActor_SetYaw(mgr->models[slot_idx], slot_yaw);
    mgr->identities[slot_idx].head = *UIV7_AS_PTR(LobbyIdentityHead, identity_src);
    mgr->identities[slot_idx].tail = identity_src[9];
    LobbyAnim_StartPose(&LOBBY_ANIM_SLOT(mgr, slot_idx)->anim_ctrl, 4, appearance->pose_kind);
    if (!mgr->active_flag)
        LobbyPreview_SetupSlotUi(mgr, slot_idx, appearance, &mgr->identities[slot_idx]);
    else {
        LobbyPreview_RequestRefresh(mgr, 1);
        mgr->fade_timer = 0;
        mgr->active_flag = 1;
    }
    LobbyChar_BindAnimSlot(mgr->models[slot_idx], 0, LobbyAnimBank_GetClip(g_LobbyAnimBank, 2 * appearance->anim_pair_id));
    LobbyChar_BindAnimSlot(mgr->models[slot_idx], 1, LobbyAnimBank_GetClip(g_LobbyAnimBank, 2 * appearance->anim_pair_id + 1));
    LobbyChar_PlayAnim(mgr->models[slot_idx], 0);
}
