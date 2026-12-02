// FUN_020c2ca8 - readable. matched: src/arm9/FUN_020c2ca8.c
/* Construct a 92-byte 2D background layer data record and initialize its resource header. */
#include <psz_engine_v4.h>

G2dBgLayerData *G2dBgLayerData_Ctor(G2dBgLayerData *bg_data)
{
    bg_data->_unk00 = 0;
    bg_data->_unk04 = 0;
    bg_data->_unk08 = 0;
    G2dBgResHdr_Init(bg_data->res_hdr);
    bg_data->vram_char_addr = 0;
    bg_data->vram_scr_addr = 0;
    bg_data->vram_pltt_addr = 0;
    bg_data->scr_bytes = 0;
    bg_data->pltt_bytes = 0;
    bg_data->bg_id = 0;
    return bg_data;
}
