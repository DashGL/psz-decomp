// FUN_020dd3a0 - readable. matched: src/arm9/FUN_020dd3a0.c
/* Compute a 64-bit DWC friend key by hashing profile ID and game code with CRC-8 or MD5 into a 7-bit tag. */
#include "psz_upper_v9.h"

u64 DwcAcc_ComputeFriendKey(u32 profile_id, u32 game_code, u32 hash_method)
{
    DwcAccFriendKeyWork work;
    u32 check_tag;
    work.pair[0] = profile_id;
    work.pair[1] = game_code;
    switch (hash_method) {
    case DWC_ACC_METHOD_CRC8:
        Upper9_Crc8InitTable(work.crc_table, DWC_ACC_CRC8_POLY);
        check_tag = Upper9_Crc8Calc(work.crc_table, work.pair, 8) & DWC_ACC_TAG_MASK;
        break;
    case DWC_ACC_METHOD_MD5:
    default:
        Upper9_Md5Init(work.md5_ctx);
        Upper9_Md5Update(work.md5_ctx, work.pair, 8);
        Upper9_Md5GetHash(work.digest, work.md5_ctx);
        check_tag = (work.digest[0] >> 1) & DWC_ACC_TAG_MASK;
        break;
    }
    return (UPPER9_TO_U64(check_tag) << 32) | profile_id;
}
