// FUN_020c2830 - readable. matched: src/arm9/FUN_020c2830.c
/* Unpack async channel-0 character data on completion, freeing the buffer on parse error or cancel. */
#include <psz_engine_v5.h>

void G2dResMgr_OnChan0Loaded(G2dBgLayerData *layer)
{
    if (layer) {
        if (!g_G2dResMgrState->canceled) {
            layer->task_chan0 = 0;
            layer->chan0_ready = 1;
            if (layer->buf_chan0) {
                if (!NNS_G2dGetUnpackedCharData(layer->buf_chan0, &layer->char_data)) {
                    if (layer->buf_chan0) {
                        psz_delete_array(layer->buf_chan0);
                        layer->buf_chan0 = 0;
                    }
                    return;
                }
            }
            if (!NNS_G2dGetUnpackedCharExtra(layer->buf_chan0, &layer->char_extra_data))
                layer->char_extra_data = 0;
            if (G2dBgLayer_IsReady(layer))
                G2dBgLayer_FinalizeLoad(layer);
        } else if (layer->buf_chan0) {
            psz_delete_array(layer->buf_chan0);
            layer->buf_chan0 = 0;
        }
    }
}
