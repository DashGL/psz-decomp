// FUN_02088114 - readable. matched: src/arm9/FUN_02088114.c
/* Pack specular/emission RGB555 colors and shininess flag into GX SPE_EMI FIFO register. */
#include <psz_net_ext.h>

void GxFifo_SetSpecularEmission(u32 specular_rgb, u32 emission_rgb, s32 use_shininess)
{
    GX_FIFO_WRITE_SPE_EMI(specular_rgb, emission_rgb, use_shininess);
}
