// FUN_0207beec - readable. matched: src/arm9/FUN_0207beec.c
/* Submit a 16-bit XYZ vertex across two writes to the GX VTX_16 FIFO register. */
#include <psz_menu_sys.h>

void GxReg_SendVtx16(u32 pos_x, u32 pos_y, u32 pos_z)
{
    GxReg_WriteVtx16(pos_x, pos_y, pos_z);
}
