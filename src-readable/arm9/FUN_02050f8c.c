// FUN_02050f8c - readable. matched: src/arm9/FUN_02050f8c.c
/* Zero the field mission area tables, store the area argument, and register table descriptors. */
#include <psz_gameplay_v5.h>

void FieldMissionCtrl_SetupAreaTables(FieldMissionCtrl *ctrl, u32 area_arg)
{
    MissionAreaTableDesc desc;

    *ctrl->room_header_count = FieldGame_GetRoomHeaderCount(g_FieldGameState);
    *ctrl->group_count = 0;
    *ctrl->entry_count = 0;
    MI_CpuFill8(ctrl->room_headers, 0, MISSION_AREA_HDR_BUF_SIZE);
    MI_CpuFill8(ctrl->groups, 0, MISSION_AREA_GRP_BUF_SIZE);
    MI_CpuFill8(ctrl->entries, 0, MISSION_AREA_ENT_BUF_SIZE);
    *ctrl->area_arg_ptr = area_arg;
    desc.header_buf = GP5_AS_U32(ctrl->room_headers);
    desc.header_count = GP5_AS_U32(*ctrl->room_header_count);
    desc.group_buf = GP5_AS_U32(ctrl->groups);
    desc.group_capacity = MISSION_AREA_MAX_ENTRIES;
    desc.group_count_ptr = GP5_AS_U32(ctrl->group_count);
    desc.entry_buf = GP5_AS_U32(ctrl->entries);
    desc.entry_capacity = MISSION_AREA_MAX_ENTRIES;
    desc.entry_count_ptr = GP5_AS_U32(ctrl->entry_count);
    MissionCtrl_RegisterTables(ctrl, &desc);
}
