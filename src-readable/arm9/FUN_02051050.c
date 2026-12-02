// FUN_02051050 - readable. matched: src/arm9/FUN_02051050.c
/* Scan the active room's groups for special prop kinds (61, 62, 66) and notify on first trigger. */
#include <psz_gameplay_v5.h>

void FieldMissionCtrl_ScanSpecialProps(FieldMissionCtrl *ctrl)
{
    if (GP5_ENUM_BOOL(g_FieldGameState->area_state == 1)) {
        MissionAreaRoomHeader *room_hdr = &ctrl->room_headers[ctrl->active_room_idx];
        s32 grp_count = room_hdr->group_count;
        s32 grp_idx;

        for (grp_idx = 0; grp_idx < grp_count; grp_idx++) {
            MissionAreaGroup *grp = &ctrl->groups[room_hdr->first_group + grp_idx];
            s32 ent_count = grp->entry_count;
            s32 ent_idx;

            for (ent_idx = 0; ent_idx < ent_count; ent_idx++) {
                MissionAreaEntry *ent = &ctrl->entries[grp->first_entry + ent_idx];
                s32 prop_kind = ent->kind;

                if ((prop_kind == MISSION_PROP_KIND_A || prop_kind == MISSION_PROP_KIND_B ||
                     prop_kind == MISSION_PROP_KIND_C) && MissionProp_CheckTrigger(ent)) {
                    MissionCtrl_OnSpecialProp(ctrl);
                    return;
                }
            }
        }
    }
}
