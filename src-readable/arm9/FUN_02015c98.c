// FUN_02015c98 - readable. matched: src/arm9/FUN_02015c98.c
/* Clip a source and destination BG screen rectangle to valid bounds and dispatch by screen format. */
#include "psz_sdk_arm_v4.h"

void NNS_G2dBGCopyScreen(void *dst_scrn, u16 *src_info, s32 src_x, s32 src_y,
                         s32 dst_x, s32 dst_y, s32 dst_w, s32 dst_h, s32 copy_w, s32 copy_h)
{
    s32 excess;

    if (dst_x < 0) {
        dst_x = -dst_x;
        src_x += dst_x;
        copy_w -= dst_x;
        dst_x = 0;
    }
    if (dst_y < 0) {
        dst_y = -dst_y;
        src_y += dst_y;
        copy_h -= dst_y;
        dst_y = 0;
    }
    excess = dst_x + copy_w;
    if (excess > dst_w)
        copy_w -= excess - dst_w;
    excess = dst_y + copy_h;
    if (excess > dst_h)
        copy_h -= excess - dst_h;
    if (src_x < 0) {
        src_x = -src_x;
        dst_x += src_x;
        copy_w -= src_x;
        src_x = 0;
    }
    if (src_y < 0) {
        src_y = -src_y;
        dst_y += src_y;
        copy_h -= src_y;
        src_y = 0;
    }
    excess = src_x + copy_w;
    if (excess > SDK_V4_S32(SDK_V4_U32(src_info[0]) >> 3))
        copy_w -= excess - SDK_V4_S32(SDK_V4_U32(src_info[0]) >> 3);
    excess = src_y + copy_h;
    if (excess > SDK_V4_S32(SDK_V4_U32(src_info[1]) >> 3))
        copy_h -= excess - SDK_V4_S32(SDK_V4_U32(src_info[1]) >> 3);
    if (copy_w <= 0 || copy_h <= 0)
        return;
    switch (src_info[3]) {
    case 0:
        NNS_V4_G2dBGCopyScreenText(dst_scrn, src_info, src_x, src_y, dst_x, dst_y, dst_w, dst_h, copy_w, copy_h);
        break;
    case 1:
        NNS_V4_G2dBGCopyScreenAffine(dst_scrn, src_info, src_x, src_y, dst_x, dst_y, dst_w, copy_w, copy_h);
        break;
    case 2:
        NNS_V4_G2dBGCopyScreenAffExt(dst_scrn, src_info, src_x, src_y, dst_x, dst_y, dst_w, copy_w, copy_h);
        break;
    }
}
