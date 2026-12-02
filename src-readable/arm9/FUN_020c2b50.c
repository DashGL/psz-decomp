// FUN_020c2b50 - readable. matched: src/arm9/FUN_020c2b50.c
/* Construct a 2D background layer wrapper by allocating its 92-byte layer data block. */
#include <psz_engine_v4.h>

G2dBgLayer *G2dBgLayer_Ctor(G2dBgLayer *layer)
{
    G2dBgLayerData *bg_data = psz_new(G2D_BG_DATA_ALLOC_SIZE);

    if (bg_data)
        bg_data = G2dBgLayerData_Ctor(bg_data);
    layer->data = bg_data;
    return layer;
}
