// FUN_0208971c - readable. matched: src/arm9/FUN_0208971c.c
/* Copy a two-word 2D UI position pair from source to destination. */
#include <psz_net.h>

void UiVec2_Copy(FxVec2 *dst_pos, FxVec2 *src_pos)
{
    dst_pos->x = src_pos->x;
    dst_pos->y = src_pos->y;
}
