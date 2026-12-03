// FUN_0205e5a4 - readable. matched: src/arm9/FUN_0205e5a4.c
/* Initialize the 3D geometry engine hardware registers, matrix stack, clear/fog state, and attribute tables. */
#include "psz_arm_tail_v1.h"

void G3X_Init(void)
{
    G3X_ResetMtxStack();
    AT1_REG_SWAP_BUFFERS = 0;
    while (AT1_G3X_IsGeometryBusy()) {}
    AT1_REG_DISP3DCNT = 0;
    AT1_REG_GXSTAT = 0;
    AT1_REG_BG0HOFS_VOFS = 0;
    AT1_REG_DISP3DCNT |= 0x2000;
    AT1_REG_DISP3DCNT |= 0x1000;
    AT1_REG_DISP3DCNT &= ~0x3002;
    AT1_REG_DISP3DCNT = (AT1_REG_DISP3DCNT & ~0x3000) | 0x10;
    AT1_REG_DISP3DCNT &= 0xcffb;
    AT1_REG_GXSTAT |= AT1_GXSTAT_FIFO_UNDER_HALF_BIT;
    AT1_REG_GXSTAT = (AT1_REG_GXSTAT & ~AT1_GXSTAT_FIFO_IRQ_MASK) | AT1_GXSTAT_FIFO_IRQ_EMPTY;
    G3X_InitMtxStack();
    AT1_REG_CLEAR_COLOR = 0;
    AT1_REG_CLEAR_DEPTH = 0x7fff;
    AT1_REG_CLRIMAGE_OFFSET = 0;
    AT1_REG_FOG_COLOR = 0;
    AT1_REG_FOG_OFFSET = 0;
    AT1_REG_BG0CNT &= ~3;
    G3X_InitTable();
    AT1_REG_POLY_ATTR = 0x001f0080;
    AT1_REG_TEXIMAGE_PARAM = 0;
    AT1_REG_PLTT_BASE = 0;
}
