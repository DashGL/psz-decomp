// FUN_02012600 - readable. matched: src/arm9/FUN_02012600.c
/* Validate a NARC binary image, locate its FATB/FNTB/FIMG blocks, and mount it into NitroFS. */
#include "psz_sdk_arm_v4.h"

int NNS_FndMountArchive(void *arc_ptr, const char *arc_name, void *narc_bin)
{
    NnsV4FndArchive *arc = arc_ptr;
    u32 fat_blk = 0, name_blk = 0, img_blk = 0;
    s32 blk_idx;
    u32 cursor;
    s32 blk_count;
    u32 img_base, name_len;

    if (!NNS_V4_FndCheckNarcHeader(narc_bin))
        return 0;
    cursor = SDK_V4_U32(narc_bin) + *SDK_V4_U16_PTR(SDK_V4_ADD_BYTES(narc_bin, 12));
    blk_count = *SDK_V4_U16_PTR(SDK_V4_ADD_BYTES(narc_bin, 14));
    for (blk_idx = 0; blk_idx < blk_count; blk_idx++) {
        switch (*SDK_V4_U32_PTR(cursor)) {
        case NNS_V4_NARC_SIG_FATB:
            fat_blk = cursor;
            break;
        case NNS_V4_NARC_SIG_FIMG:
            img_blk = cursor;
            break;
        case NNS_V4_NARC_SIG_FNTB:
            name_blk = cursor;
            break;
        }
        cursor += *SDK_V4_U32_PTR(cursor + 4);
    }
    NITRO_V4_FsInitArchive(arc);
    arc->header = narc_bin;
    arc->fat_data = SDK_V4_PTR(fat_blk);
    img_base = img_blk + 8;
    arc->file_image = SDK_V4_PTR(img_base);
    name_len = MSL_V4_StrLen(arc_name);
    if (!NITRO_V4_FsRegisterArchiveName(arc, arc_name, name_len))
        return 0;
    if (NITRO_V4_FsLoadArchive(arc, img_base,
                               fat_blk + 12 - img_base, *SDK_V4_U32_PTR(fat_blk + 4) - 12,
                               name_blk + 8 - img_base, *SDK_V4_U32_PTR(name_blk + 4) - 8, 0, 0))
        return 1;
    NITRO_V4_FsReleaseArchiveName(arc);
    return 0;
}
