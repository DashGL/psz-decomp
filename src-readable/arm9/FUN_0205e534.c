// FUN_0205e534 - readable. matched: src/arm9/FUN_0205e534.c
/* Submit a G3OP_MTX_LOAD_4x4 command and stream 16 fixed-point words into GXFIFO. */
#include <psz_nns_g3d.h>

void G3_LoadMtx44(const MtxFx44 *mtx)
{
    NNS3D_REG_GXFIFO = G3OP_MTX_LOAD_4x4;
    G3i_SendMtx44Words(mtx, NNS3D_REG_GXFIFO_PTR);
}
