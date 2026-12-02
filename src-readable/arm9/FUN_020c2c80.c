// FUN_020c2c80 - readable. matched: src/arm9/FUN_020c2c80.c
/* Return 1 if the BG layer's backing data descriptor is ready, else 0. */
#include <psz_engine_ext.h>

s32 BgLayer_IsLoaded(BgLayer *layer)
{
    return BgLayerData_IsReady(layer->data);
}
