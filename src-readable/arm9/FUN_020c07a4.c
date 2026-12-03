// FUN_020c07a4 - readable. matched: src/arm9/FUN_020c07a4.c
/* Compact the 64-slot friend roster keys and parallel metadata table by moving valid entries down. */
#include "psz_upper_v7.h"
#pragma opt_propagation off

void FriendRoster_CompactValidEntries(void)
{
    UpperFriendKeyRecord *dst_key = g_FriendRosterKeys;
    UpperFriendKeyRecord *end_key = dst_key + UPPER_ROSTER_MAX_FRIENDS;
    UpperFriendKeyRecord *src_key;
    UpperFriendMetadata *dst_meta = g_FriendRosterMeta;
    UpperFriendMetadata *src_meta;
    while (dst_key < end_key) {
        if (Dwc_IsFriendDataValid(dst_key) != 1) {
            src_key = dst_key + 1;
            src_meta = dst_meta + 1;
            while (src_key < end_key) {
                if (Dwc_IsFriendDataValid(src_key) == 1) {
                    *dst_key = *src_key;
                    dst_meta->flag_a = src_meta->flag_a;
                    dst_meta->flag_b = src_meta->flag_b;
                    dst_meta->flag_c = src_meta->flag_c;
                    dst_meta->flag_d = src_meta->flag_d;
                    dst_meta->short_e = src_meta->short_e;
                    dst_meta->short_f = src_meta->short_f;
                    dst_meta->friend_key = src_meta->friend_key;
                    dst_meta->nick = src_meta->nick;
                    dst_meta->comment = src_meta->comment;
                    MI_CpuFill8(src_key, 0, sizeof(UpperFriendKeyRecord));
                    FriendMeta_Reset(src_meta);
                    break;
                }
                src_key++;
                src_meta++;
            }
            if (src_key >= end_key)
                break;
        }
        dst_key++;
        dst_meta++;
    }
}
