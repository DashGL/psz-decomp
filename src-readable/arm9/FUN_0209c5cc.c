// FUN_0209c5cc - readable. matched: src/arm9/FUN_0209c5cc.c
/* Refresh the party status board's leader readiness flag and per-player status condition flags. */
#include <psz_ui_v7.h>

void PartyStatusBoard_Refresh(PartyStatusBoard *board)
{
    void *leader_obj = FieldActor_FindById(Party_GetLeaderActorId());
    s32 ply_idx;

    if (leader_obj) {
        if (Actor_IsCombatReady(leader_obj))
            board->leader_active = 1;
        else
            board->leader_active = 0;
    }
    for (ply_idx = 0; ply_idx < PARTY_STATUS_PLAYERS; ply_idx++) {
        s32 flag_idx;
        PartyMemberFlags *member_row;

        if (!FieldActor_FindById(ply_idx))
            continue;
        flag_idx = 3;
        member_row = UIV7_STRIDE_PTR(PartyMemberFlags, board, ply_idx, 28);
        for (; flag_idx >= 0; flag_idx--) {
            if (PartyStatus_QueryFlag(flag_idx, ply_idx))
                member_row->flags[flag_idx] = 1;
            else {
                member_row->flags[flag_idx] = 0;
                break;
            }
        }
        for (; flag_idx >= 0; flag_idx--)
            member_row->flags[flag_idx] = 0;
        if (PartyStatus_QueryFlag(4, ply_idx))
            member_row->flags[4] = 1;
        else
            member_row->flags[4] = 0;
        for (flag_idx = 5; flag_idx <= 10; flag_idx++) {
            if (PartyStatus_QueryFlag(flag_idx, ply_idx))
                member_row->flags[flag_idx] = 1;
            else
                member_row->flags[flag_idx] = 0;
        }
        if (PartyStatus_QueryFlag(11, ply_idx))
            member_row->flags[11] = 1;
        else
            member_row->flags[11] = 0;
        for (flag_idx = 0; flag_idx < 4; flag_idx++) {
            s32 pair_idx = flag_idx * 2 + 12;
            if (PartyStatus_QueryFlag(pair_idx, ply_idx)) {
                member_row->flags[pair_idx] = 1;
                member_row->flags[pair_idx + 1] = 0;
            } else {
                member_row->flags[pair_idx] = 0;
                member_row->flags[pair_idx + 1] = 1;
            }
        }
    }
}
