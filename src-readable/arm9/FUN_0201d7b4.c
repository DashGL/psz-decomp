// FUN_0201d7b4 - readable. matched: src/arm9/FUN_0201d7b4.c
/* Look up an animation resource by index in the first data block dictionary of a G3D resource file. */
#include <psz_sdk_arm_v3.h>

void *NNS_G3dGetAnmByIdx(const NnsV3G3dResFileHeader *res_file, u32 idx)
{
    if (res_file) {
        const u8 *first_blk = NNS_V3_G3D_FIRST_BLOCK(res_file);
        const u32 *entry = SDK_V3_CU32_PTR(NNS_V3_G3dGetResDictData(NNS_V3_G3D_BLOCK_DICT(first_blk), idx));
        if (entry)
            return SDK_V3_PTR(first_blk + *entry);
    }
    return 0;
}
