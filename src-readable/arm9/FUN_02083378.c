// FUN_02083378 - readable. matched: src/arm9/FUN_02083378.c
/* Validate dimension size and margin inset, then initialize a GridSpan interval. */
#include <psz_save.h>

void GridSpan_Init(GridSpan *span, s32 dim_size, s32 margin)
{
    s32 inner_len;

    if (dim_size < GRID_SPAN_MIN_SIZE || dim_size > GRID_SPAN_MAX_SIZE)
        dim_size = GRID_SPAN_DEFAULT_SIZE;
    if (margin < 0 || (dim_size - 1) / 2 < margin)
        margin = 0;
    inner_len = dim_size - 2 * margin - 1;
    if (inner_len < 0)
        inner_len = 0;
    span->length = inner_len;
    span->start = margin;
    span->cursor = 0;
}
