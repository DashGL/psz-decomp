// FUN_020dd528 - readable. matched: src/arm9/FUN_020dd528.c
/* Format a GameSpy login identifier string combining the Base32 user ID, 4-char game code, and password. */
#include "psz_upper_v9.h"

s32 DwcAcc_FormatAuthId(const void *login_record, u32 game_code, char *auth_id_out)
{
    u8 encoded_buf[DWC_ACC_ID_TEXT_BUF_SIZE];
    u64 user_id = DwcAcc_GetUserId(login_record);
    u32 password;
    DwcAcc_EncodeBase32(UPPER9_TO_U32(user_id), UPPER9_TO_U32(user_id >> 32), DWC_ACC_LOGIN_ID_BITS, encoded_buf + DWC_ACC_ID_OUT_MAX_LEN);
    password = DwcAcc_GetPassword(login_record);
    DwcAcc_EncodeBase32(password, 0, DWC_ACC_PASSWORD_BITS, encoded_buf);
    return Upper9_OsSNPrintf(auth_id_out, DWC_ACC_ID_OUT_MAX_LEN, g_DwcAccAuthIdFmt, encoded_buf + DWC_ACC_ID_OUT_MAX_LEN,
                             UPPER9_TO_U8(game_code >> 24), UPPER9_TO_U8(game_code >> 16),
                             UPPER9_TO_U8(game_code >> 8), UPPER9_TO_U8(game_code), encoded_buf);
}
