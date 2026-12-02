// FUN_020b4b30 - readable. matched: src/arm9/FUN_020b4b30.c
/* Copy the 4-byte item key and 12-byte body from src into dst. */
#include <psz_shop_ui.h>

void ZoneEntry_CopyPayload(const ZoneEntrySrc *src, ZoneEntryDst *dst)
{
    dst->key = src->key;
    dst->body = src->body;
}
