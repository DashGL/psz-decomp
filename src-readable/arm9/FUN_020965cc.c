// FUN_020965cc - readable. matched: src/arm9/FUN_020965cc.c
/* Recruit an NPC ally into the next party slot (up to 3), building its profile and equipment from the NPC database. */
#define G8_USE_ARM_CPUFILLFAST
#include "psz_game_v8.h"

int NpcRecruitMgr_AddAlly(G8NpcRecruitMgr *mgr, int npc_id)
{
    G8NpcProfileBuf npc_prof;
    int equip_buf[4], extra_buf[4];
    G8NpcAiRecord ai_rec;
    int assigned_slot;
    if (!G8NetMode_CanRecruitNpc(g_G8NetModeState_Unk))
        return -1;
    if (!mgr->enabled)
        return -1;
    assigned_slot = -1;
    if (mgr->ally_count < 3 && G8NpcRecruit_FindById(mgr, npc_id) == -1) {
        int guest_flag, preset_val;
        G8ListNode_Init(npc_prof.head_a);
        G8ListNode_Init(npc_prof.head_b);
        G8_ArmCpuFillFast(0, &npc_prof, sizeof(npc_prof));
        G8NpcDB_FillInfoC(G8AiPresetDB_Get(), npc_prof.info_c, npc_id);
        G8NpcDB_FillProfileHead(G8AiPresetDB_Get(), &npc_prof, npc_id);
        G8NpcDB_FillBodyD(G8AiPresetDB_Get(), npc_prof.body_d, npc_id);
        G8PartySub_ResetBC(equip_buf);
        G8_ROLL_NPC_EQUIP(G8AiPresetDB_Get(), equip_buf, npc_id, 0);
        G8PartySub_ResetBC(extra_buf);
        G8NpcDB_FillExtra(G8AiPresetDB_Get(), extra_buf, npc_id);
        guest_flag = 1;
        if (G8_SELECT_NZ(mgr->guest_mask & (1 << npc_id)))
            guest_flag = 0;
        assigned_slot = PartyMgr_RegisterMember(G8_AS_PARTY_PROFILE_SRC(&npc_prof),
                                                equip_buf, extra_buf, mgr->ally_count + 1, guest_flag);
        G8NpcAiRecord_Read(&ai_rec, assigned_slot);
        if (mgr->ally_count >= 0 && mgr->ally_count < 3)
            preset_val = mgr->preset_vals[mgr->ally_count];
        else
            preset_val = 0;
        ai_rec.preset_val = preset_val;
        G8NpcAiRecord_Write(&ai_rec, assigned_slot);
        mgr->links[mgr->ally_count].party_slot = assigned_slot;
        mgr->links[mgr->ally_count].npc_id = npc_id;
        mgr->ally_count++;
    }
    return assigned_slot;
}
