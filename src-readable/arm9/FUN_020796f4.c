// FUN_020796f4 - readable. matched: src/arm9/FUN_020796f4.c
/* Copy a 16-byte quest camera keyframe (3 orientation angles, distance, and FOV). */
#include <psz_gameplay_v4.h>

QuestCamKey *QuestCamKey_Copy(QuestCamKey *dst, QuestCamKey *src)
{
    dst->angle_x = src->angle_x;
    dst->angle_y = src->angle_y;
    dst->angle_z = src->angle_z;
    dst->dist = src->dist;
    dst->fov = src->fov;
    return dst;
}
