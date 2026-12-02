// FUN_0205e71c - readable. matched: src/arm9/FUN_0205e71c.c
/* Flush the 3D geometry FIFO and spin until the geometry engine reports idle. */
#include <psz_nns_g3d.h>

void G3X_ResetFlush(void)
{
    G3Xi_SendFlushCommand(NNS3D_REG_GXFIFO_PTR);
    G3X_WaitGeometryIdle();
}
