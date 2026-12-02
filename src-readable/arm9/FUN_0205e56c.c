// FUN_0205e56c - readable. matched: src/arm9/FUN_0205e56c.c
/* Submit a G3OP_MTX_MULT_4x3 command and stream 12 fixed-point words into GXFIFO. */
#include <psz_nns_g3d.h>

void G3_MultMtx43(const MtxFx43 *mtx)
{
    NNS3D_REG_GXFIFO = G3OP_MTX_MULT_4x3;
    G3i_SendMtx43Words(mtx, NNS3D_REG_GXFIFO_PTR);
}
