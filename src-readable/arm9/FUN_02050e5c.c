// FUN_02050e5c - readable. matched: src/arm9/FUN_02050e5c.c
/* Construct the field mission controller, binding static area table buffers and clearing state. */
#include <psz_gameplay_v5.h>

FieldMissionCtrl *FieldMissionCtrl_Ctor(FieldMissionCtrl *ctrl)
{
    s32 slot_idx;

    ctrl->room_headers = GP5_AS_ROOM_HEADERS(g_MissionHeaderBuf);
    ctrl->room_header_count = GP5_AS_S32_PTR(g_MissionHeaderCountBuf);
    ctrl->groups = GP5_AS_MISSION_GROUPS(g_MissionGroupBuf);
    ctrl->group_count = GP5_AS_S32_PTR(g_MissionGroupCountBuf);
    ctrl->entries = GP5_AS_MISSION_ENTRIES(g_MissionEntryBuf);
    ctrl->entry_count = GP5_AS_S32_PTR(g_MissionEntryCountBuf);
    ctrl->area_arg_ptr = GP5_AS_U32_PTR(g_MissionAreaArgBuf);
    ctrl->active_room_idx = -1;
    ctrl->prev_room_idx = -1;
    ctrl->has_remote_peer = 0;
    ctrl->trigger_requested = 0;
    ctrl->state = 0;
    ctrl->clear_counter_ptr = 0;
    ctrl->sub_gate = 0;
    ctrl->_unk68 = 0;
    ctrl->target_room_x = -1;
    ctrl->target_room_y = -1;
    FieldCache_Init(ctrl->sub_cache);
    for (slot_idx = 0; slot_idx < MISSION_COUNTER_SLOTS; slot_idx++)
        ctrl->counters[slot_idx] = 0;
    return ctrl;
}
