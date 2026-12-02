// FUN_0205e588 - readable. matched: src/arm9/FUN_0205e588.c
/* Submit a G3OP_MTX_MULT_3x3 command and stream 9 fixed-point words into GXFIFO. */
#include <psz_nns_g3d.h>

void G3_MultMtx33(const MtxFx33 *mtx)
{
    NNS3D_REG_GXFIFO = G3OP_MTX_MULT_3x3;
    MI_Copy36B(mtx, NNS3D_REG_GXFIFO_PTR);
}
