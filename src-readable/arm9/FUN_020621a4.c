// FUN_020621a4 - readable. matched: src/arm9/FUN_020621a4.c
/* Update the 330-byte Multiboot member list, active player count/bitmap, and sequence number. */
#include "psz_nitro_arm_v5.h"

u32 MB_UpdateGameInfoMember(MBGameInfo *game_info, const void *member_data, u32 player_bitmap, u32 change_flag)
{
    u32 player_count = 1;
    u32 next_seq;
    s32 bit_idx;
    MI_CpuCopy16(member_data, game_info->member_info, MB_MEMBER_LIST_BYTES);
    for (bit_idx = 0; bit_idx < MB_MAX_CHILD; bit_idx++) {
        if (player_bitmap & (2u << bit_idx))
            player_count = (player_count + 1) & 0xff;
    }
    game_info->now_player_num = N5_U8(player_count);
    game_info->now_player_flag = N5_U16(player_bitmap | 1);
    game_info->change_player_flag = N5_U16(change_flag);
    next_seq = game_info->seq_no_volat + 1;
    game_info->seq_no_volat = N5_U8(next_seq);
    return next_seq;
}
