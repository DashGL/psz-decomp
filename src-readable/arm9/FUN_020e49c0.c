// FUN_020e49c0 - readable. matched: src/arm9/FUN_020e49c0.c
/* Parse slash-delimited decimal integers from a match buddy command and dispatch. */
#include "psz_upper_v6.h"

void DwcMatch_ParseBuddyCommand(s32 unused_ctx, s32 sender_pid, const char *cmd_str)
{
    char token_buf[16];
    s32 parsed_args[DWC_MATCH_BUDDY_MAX_TOKENS];
    s32 arg_count = 0;
    for (; arg_count < DWC_MATCH_BUDDY_MAX_TOKENS; arg_count++) {
        if (DwcMatch_ExtractSlashToken(token_buf, cmd_str + 1, arg_count) == -1)
            break;
        parsed_args[arg_count] = Upper6_StrToL(token_buf, 0, 10);
    }
    Upper6_DwcMatch_DispatchCommand(UPPER6_TO_U8(cmd_str[0]), sender_pid, 0, 0, parsed_args, arg_count);
}
