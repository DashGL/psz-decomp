// FUN_020c28a4 - readable. matched: src/arm9/FUN_020c28a4.c
/* Unpack async channel-1 screen data on completion and finalize the BG layer when all channels ready. */
#include <psz_engine_v5.h>

void G2dResMgr_OnChan1Loaded(G2dBgLayerData *layer)
{
    if (layer) {
        if (!g_G2dResMgrState->canceled) {
            layer->task_chan1 = 0;
            layer->chan1_ready = 1;
            if (layer->buf_chan1) {
                if (!NNS_G2dGetUnpackedScreenData(layer->buf_chan1, &layer->scrn_data)) {
                    if (layer->buf_chan1) {
                        psz_delete_array(layer->buf_chan1);
                        layer->buf_chan1 = 0;
                    }
                }
            }
            if (G2dBgLayer_IsReady(layer))
                G2dBgLayer_FinalizeLoad(layer);
        } else if (layer->buf_chan1) {
            psz_delete_array(layer->buf_chan1);
            layer->buf_chan1 = 0;
        }
    }
}
