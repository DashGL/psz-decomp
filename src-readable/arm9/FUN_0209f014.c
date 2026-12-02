// FUN_0209f014 - readable. matched: src/arm9/FUN_0209f014.c
/* Format the effect asset path for a validated WorldFxSlot and queue an async load. */
#include <psz_world_fx.h>

s32 WorldFxLoader_RequestAsync(WorldFxLoader *loader, WorldFxSlot *slot_desc)
{
    char path_buf[WORLDFX_PATH_BUF_BYTES];

    if (loader->load_ctx && WorldFxSlot_IsValid(slot_desc)) {
        OS_SNPrintf(path_buf, WORLDFX_PATH_BUF_BYTES,
                    g_WorldFxPathTemplates[slot_desc->type_id], slot_desc->sub_id);
        return WorldFxLoader_QueueAsync(path_buf, loader->load_ctx,
                                        WorldFxLoader_OnLoaded, loader);
    }
    return 0;
}
