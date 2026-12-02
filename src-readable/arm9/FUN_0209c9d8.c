// FUN_0209c9d8 - readable. matched: src/arm9/FUN_0209c9d8.c
/* Destroy and free the singleton TextTableCache object and clear its global pointer. */
#include <psz_net_ext.h>

extern TextTableObj *g_TextTableCache;

void TextTableCache_Destroy(void)
{
    TextTableObj *cache_obj = g_TextTableCache;

    if (cache_obj) {
        if (cache_obj) {
            TextTable_Dtor(cache_obj);
            psz_delete(cache_obj);
        }
        g_TextTableCache = 0;
    }
}
