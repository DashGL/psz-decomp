// FUN_02082b30 - readable. matched: src/arm9/FUN_02082b30.c
/* Initialize a room descriptor for room_type and roll against the rare-room threshold (per 10000). */
#include <psz_gameplay_v5.h>

void RoomMap_ApplyRoomTypeWithRareRoll(void *room_map, s32 room_type)
{
    s32 desc_words[5];
    RoomRareSettings cfg_copy, cfg_raw;
    s32 rare_mode;

    RoomDesc_Init(desc_words, room_type, 1, 0, 0, 1);
    rare_mode = -1;
    if (room_type && room_type != MISSION_ROOM_TYPE_BOSS) {
        s32 tier_idx;
        u32 roll_val;
        u32 threshold;

        StageCtrl_GetRoomSettings(&cfg_raw, StageCtrl_GetInstance());
        cfg_copy = cfg_raw;
        roll_val = QuestRng_NextRange(QuestRng_GetInstance(), ROOM_RARE_ROLL_MAX);
        tier_idx = cfg_copy.rare_tier_idx;
        if (tier_idx < 0)
            threshold = 0;
        else if (tier_idx >= 5)
            threshold = 0;
        else
            threshold = cfg_copy.rare_thresholds[tier_idx];
        if (GP5_ENUM_BOOL(roll_val < threshold))
            rare_mode = ROOM_RARE_MODE;
    }
    RoomMap_CommitDescriptor(room_map, desc_words, rare_mode);
}
