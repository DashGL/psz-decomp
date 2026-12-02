// FUN_020316e8 - readable. matched: src/arm9/FUN_020316e8.c
/* Copy four signed bytes between two stage descriptor quads. */
#include <psz_stage_v2.h>

void StageByteQuad_Copy(StageByteQuad *out_quad, const StageByteQuad *in_quad)
{
    out_quad->data[0] = in_quad->data[0];
    out_quad->data[1] = in_quad->data[1];
    out_quad->data[2] = in_quad->data[2];
    out_quad->data[3] = in_quad->data[3];
}
