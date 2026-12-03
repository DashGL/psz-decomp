// FUN_020b1df0 - readable. matched: src/arm9/FUN_020b1df0.c
/* Apply a timed player status buff whose duration scales with the equipped weapon's grind level. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayerBuff_ApplyScaledDuration(BuffCastTriggerReq *req)
{
    u32 wpn_words[4];
    PlayerBuffActorObj *ply_obj = LocalPlayer_GetBuffActor();
    s32 grind_pct;
    s32 buff_kind;
    s32 target_id;

    if (!ply_obj || BuffSource_IsLocalPlayer(req->caster_id) != 1)
        return;
    PlayerBuffStatBlock stats_copy = ply_obj->buff_stats;
    if (ply_obj->equip_iface.read_weapon_words(wpn_words) == 1)
        grind_pct = UIV7_EXTRACT_S7_AT25(wpn_words[1]);
    else
        grind_pct = 0;
    buff_kind = PlayerActor_GetActiveBuffKind(ply_obj);
    if (buff_kind > 0 && buff_kind <= 4) {
        switch (buff_kind) {
        case 1:
            target_id = PlayerActor_GetBuffTargetId(ply_obj);
            BuffMgr_ApplyTimedBuff(ply_obj->buff_mgr, target_id,
                stats_copy.base_secs * BUFF_DURATION_FPS + (stats_copy.grind_bonus_secs * grind_pct * BUFF_DURATION_FPS) / BUFF_DURATION_PERCENT_DIV,
                buff_kind);
            break;
        case 2:
            target_id = PlayerActor_GetBuffTargetId(ply_obj);
            BuffMgr_ApplyTimedBuff(ply_obj->buff_mgr, target_id,
                stats_copy.base_secs * BUFF_DURATION_FPS + (stats_copy.grind_bonus_secs * grind_pct * BUFF_DURATION_FPS) / BUFF_DURATION_PERCENT_DIV,
                buff_kind);
            break;
        case 3:
            target_id = PlayerActor_GetBuffTargetId(ply_obj);
            BuffMgr_ApplyTimedBuff(ply_obj->buff_mgr, target_id,
                stats_copy.base_secs * BUFF_DURATION_FPS + (stats_copy.grind_bonus_secs * grind_pct * BUFF_DURATION_FPS) / BUFF_DURATION_PERCENT_DIV,
                buff_kind);
            break;
        case 4:
            target_id = PlayerActor_GetBuffTargetId(ply_obj);
            BuffMgr_ApplyTimedBuff(ply_obj->buff_mgr, target_id,
                stats_copy.base_secs * BUFF_DURATION_FPS + (stats_copy.grind_bonus_secs * grind_pct * BUFF_DURATION_FPS) / BUFF_DURATION_PERCENT_DIV,
                buff_kind);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
