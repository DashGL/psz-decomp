// FUN_0205e924 - readable. matched: src/arm9/FUN_0205e924.c
/* Copy a 32-byte fog density lookup table into REG_FOG_TABLE. */
#include <psz_nns_g3d.h>

void G3X_SetFogTable(const void *fog_table)
{
    MI_Copy32B(fog_table, NNS3D_REG_FOG_TABLE);
}
