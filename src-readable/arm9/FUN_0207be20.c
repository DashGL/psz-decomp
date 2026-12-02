// FUN_0207be20 - readable. matched: src/arm9/FUN_0207be20.c
/* Write specular color, emission color, and shininess-table flag to the GX SPE_EMI FIFO register. */
#include <psz_menu_sys.h>

void GxReg_SetSpecularEmission(u32 specular_rgb, u32 emission_rgb, int use_shininess)
{
    GxReg_WriteSpeEmi(specular_rgb, emission_rgb, use_shininess);
}
