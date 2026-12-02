// FUN_020c3440 - readable. matched: src/arm9/FUN_020c3440.c
/* Return 1 if a sprite's integer-scaled bounding box translated by pos lies strictly inside viewport. */
#include <psz_engine_ext.h>

s32 SpriteBounds_IsInsideViewport(const SpriteBoxRect *rect, const SpritePosFx32 *pos,
                                  const ViewportBoundsFx32 *viewport)
{
    const s16 *edges = &rect->min_x;
    fx32 rel_x = pos->x - viewport->cam_x;
    fx32 rel_y = pos->y - viewport->cam_y;
    fx32 scaled_r = edges[2] * FX32_ONE;
    fx32 right = scaled_r + rel_x;
    fx32 scaled_l = edges[0] * FX32_ONE;
    fx32 left = scaled_l + rel_x;
    fx32 scaled_b = edges[3] * FX32_ONE;
    fx32 bottom = scaled_b + rel_y;
    fx32 scaled_t = edges[1] * FX32_ONE;
    fx32 top = scaled_t + rel_y;

    if (0 < top && bottom < viewport->height && 0 < left && right < viewport->width)
        return 1;
    return 0;
}
