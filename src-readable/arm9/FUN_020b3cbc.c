// FUN_020b3cbc - readable. matched: src/arm9/FUN_020b3cbc.c
/* Resolve the ZoneCard for src->lookup_key, falling back to src or lazy-inited g_ZoneCardDefault. */
#include <psz_shop_ui.h>

void *ZoneCard_ResolveOrDefault(ZoneCardSource *src, int allow_fallback)
{
    int rec_id = ZoneCard_LookupId(&src->lookup_key);

    if (rec_id >= 0) {
        ZoneCardRecord *rec = ZoneCard_GetRecordById(rec_id);

        if (rec)
            return &rec->card;
    }
    if (!allow_fallback)
        return src;
    {
        u32 guard_flags = g_ZoneCardGuard.init_flags;

        if (!(guard_flags & ZONE_CARD_GUARD_INIT)) {
            g_ZoneCardGuard.header_a = 0;
            g_ZoneCardGuard.header_b = 0;
            g_ZoneCardGuard.init_flags = guard_flags | ZONE_CARD_GUARD_INIT;
        }
    }
    return g_ZoneCardDefault;
}
