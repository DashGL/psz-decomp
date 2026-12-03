// FUN_020d8314 - readable. matched: src/arm9/FUN_020d8314.c
/* Tokenize backslash-separated key/value pairs and store valid non-excluded entries on an SBServer. */
#include "psz_upper_v8.h"

void Sb_ServerParseKeyVals(SbServer *server, char *payload)
{
    char *key_tok = Sb_StrTok(payload + 1, SB_KEY_DELIM);
    while (key_tok) {
        const char *val_tok = Sb_StrTok(0, SB_KEY_DELIM);
        if (!val_tok)
            val_tok = g_SbServerEmptyStr;
        if (Sb_IsValidKeyName(key_tok) && Sb_IsExcludedKey(key_tok) == 0)
            Sb_ServerAddKeyValue(server, key_tok, val_tok);
        key_tok = Sb_StrTok(0, SB_KEY_DELIM);
    }
}
