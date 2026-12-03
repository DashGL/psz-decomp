// FUN_02062014 - readable. matched: src/arm9/FUN_02062014.c
/* Populate a Multiboot MBGameInfo descriptor from a game registry entry and parent user info. */
#include "psz_nitro_arm_v5.h"

void MB_InitSendGameInfo(MBGameInfo *game_info, const MBGameRegistry *reg, const void *parent_user)
{
    MI_CpuFill16(0, game_info, MB_GAMEINFO_BYTES);
    game_info->icon_load_failed = 0;
    if ((MBi_LoadIconFile(reg->icon_char_path, game_info->icon_pltt, 1) == 0) |
        (MBi_LoadIconFile(reg->icon_pltt_path, game_info->icon_pltt, 0) == 0)) {
        game_info->icon_load_failed = 1;
        MI_CpuFillFast(0, game_info, MB_ICON_TOTAL_BYTES);
    }
    game_info->ggid = reg->ggid;
    if (parent_user)
        MI_CpuCopy16(parent_user, game_info->parent_user, MB_USER_INFO_BYTES);
    game_info->max_player_num = reg->max_player_num;
    MI_CpuCopy16(reg->game_name, game_info->game_name, N5_U16(MBi_WStrLen(reg->game_name) << 1));
    MI_CpuCopy16(reg->game_intro, game_info->game_intro, MB_GAME_DESC_BYTES);
    game_info->now_player_num = 1;
    game_info->now_player_flag = 1;
    game_info->game_info_version = 1;
}
