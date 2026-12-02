// FUN_020794c4 - readable. matched: src/arm9/FUN_020794c4.c
/* Copy a 3-component 16-bit quest vector and return the destination pointer. */
#include <psz_gameplay_v2.h>

QuestVec16 *QuestVec16_Copy(QuestVec16 *dst_vec, const QuestVec16 *src_vec)
{
    dst_vec->x = src_vec->x;
    dst_vec->y = src_vec->y;
    dst_vec->z = src_vec->z;
    return dst_vec;
}
