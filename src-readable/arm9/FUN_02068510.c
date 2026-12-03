// FUN_02068510 - readable. matched: src/arm9/FUN_02068510.c
/* Populate an OSOwnerInfo struct from the DS NVRAM user settings block at 0x027ffc80. */
#include "psz_nitro_arm_v5.h"

static inline OSUserInfoNvramOwner *OSi_GetOwnerNvram(void)
{
    return N5_HW_OWNER_INFO_NVRAM;
}

void OS_GetOwnerInfo(OSOwnerInfo *info)
{
    info->language = OSi_GetOwnerNvram()->language;
    info->favorite_color = OSi_GetOwnerNvram()->favorite_color;
    info->birthday_month = OSi_GetOwnerNvram()->birthday_month;
    info->birthday_day = OSi_GetOwnerNvram()->birthday_day;
    info->nick_name_length = OSi_GetOwnerNvram()->nick_name_length;
    info->comment_length = OSi_GetOwnerNvram()->comment_length;
    MI_CpuCopy16(OSi_GetOwnerNvram()->nick_name, info->nick_name, OS_OWNER_NICKNAME_BYTES);
    MI_CpuCopy16(OSi_GetOwnerNvram()->comment, info->comment, OS_OWNER_COMMENT_BYTES);
    info->_pad_18 = 0;
    info->_pad_50 = 0;
}
