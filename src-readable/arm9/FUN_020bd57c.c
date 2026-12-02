// FUN_020bd57c - readable. matched: src/arm9/FUN_020bd57c.c
/* Copy a 20-byte Wi-Fi peer profile record from src to dst and return dst. */
#include <psz_engine_ext.h>

WifiPeerProfile *WifiPeerProfile_Copy(WifiPeerProfile *dst, const WifiPeerProfile *src)
{
    dst->name = src->name;
    dst->class_id = src->class_id;
    dst->race_id = src->race_id;
    dst->level = src->level;
    return dst;
}
