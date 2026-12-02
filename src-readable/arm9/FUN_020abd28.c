// FUN_020abd28 - readable. matched: src/arm9/FUN_020abd28.c
/* Copy an ActorMotionRec including flags, timestamps, 3x3 matrix, and parameters. */
#include <psz_shop_ui.h>

ActorMotionRec *ActorMotionRec_Copy(ActorMotionRec *dst, const ActorMotionRec *src)
{
    dst->flags[0] = src->flags[0];
    dst->flags[1] = src->flags[1];
    dst->flags[2] = src->flags[2];
    dst->flags[3] = src->flags[3];
    dst->stamp_start = src->stamp_start;
    dst->matrix = src->matrix;
    dst->param_a = src->param_a;
    dst->param_b = src->param_b;
    dst->param_c = src->param_c;
    dst->stamp_end = src->stamp_end;
    return dst;
}
