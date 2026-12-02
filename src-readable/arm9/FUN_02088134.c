// FUN_02088134 - readable. matched: src/arm9/FUN_02088134.c
/* Pack lighting, polygon mode, cull mode, ID, alpha, and flags into GX POLYGON_ATTR register. */
#include <psz_net_ext.h>

void GxFifo_SetPolygonAttr(u32 light_mask, u32 poly_mode, u32 cull_mode, u32 poly_id, u32 alpha, u32 misc_flags)
{
    GX_FIFO_WRITE_POLY_ATTR(light_mask, poly_mode, cull_mode, poly_id, alpha, misc_flags);
}
