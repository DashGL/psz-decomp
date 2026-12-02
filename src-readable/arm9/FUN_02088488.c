// FUN_02088488 - readable. matched: src/arm9/FUN_02088488.c
/* Compute fixed-point X/Y/Z camera preset offsets from alignment mode and vertical direction. */
#include <psz_net_ext.h>

s32 StageCamPreset_ComputeOffset(StageCamPreset *preset)
{
    switch (preset->align_mode) {
    case 0:
        preset->offset_x = STAGE_CAM_OFFSET_LEFT;
        break;
    case 1:
        preset->offset_x = STAGE_CAM_OFFSET_RIGHT;
        break;
    default:
        preset->offset_x = 0;
        break;
    }
    preset->offset_x -= preset->base_x;
    preset->offset_y = STAGE_CAM_Y_FROM_DIR(preset->vertical_dir);
    preset->offset_z = STAGE_CAM_OFFSET_Z;
    return 1;
}
