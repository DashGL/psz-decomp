// FUN_02088158 - readable. matched: src/arm9/FUN_02088158.c
/* Submit a 16-bit fixed-point 3D vertex as two ordered writes to the GX VTX_16 FIFO port. */
#include <psz_net_ext.h>

void GxFifo_SubmitVertex16(u32 pos_x, u32 pos_y, u32 pos_z)
{
    GX_FIFO_WRITE_VTX16_XY(pos_x, pos_y);
    GX_FIFO_WRITE_VTX16_Z(pos_z);
}
