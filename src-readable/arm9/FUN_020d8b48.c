// FUN_020d8b48 - readable. matched: src/arm9/FUN_020d8b48.c
/* Copy a key string and parameter into a key-update payload and send it to the list. */
#include "psz_upper_v5.h"

void ServerBrowser_SendKeyUpdate(SbServerBrowser *browser, s32 key_id, const char *key_text, s32 key_type)
{
    SbKeyUpdateMsg msg;
    msg.key_type = key_type;
    Upper5_StrCpy(msg.text, key_text);
    SbServerList_SendKeyUpdate(browser->server_list_embed, key_id, msg);
}
