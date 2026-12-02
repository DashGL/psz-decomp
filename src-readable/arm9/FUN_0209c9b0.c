// FUN_0209c9b0 - readable. matched: src/arm9/FUN_0209c9b0.c
/* Lazily allocate and initialize the global item text table cache if it has not been created. */
#include <psz_ui_v3.h>

void ItemTextCache_EnsureInit(void)
{
    if (!g_ItemTextCache) {
        TextTable *cache = psz_new(ITEM_TEXT_CACHE_BYTES);

        if (cache)
            cache = TextTable_Ctor(cache, g_ItemTextResPath);
        g_ItemTextCache = cache;
    }
}
