// FUN_0204fbd0 - readable. matched: src/arm9/FUN_0204fbd0.c
/* Return 1 when a MagHolder has a secondary MagRender with a valid model ID (!= 0xffff). */
#include <psz_combat.h>

s32 MagHolder_HasSecondaryRender(MagHolder *holder)
{
    s32 has_render = 0;
    MagRender *render = holder->secondary;

    if (render && render->model_id != MAG_RENDER_MODEL_NONE)
        has_render = 1;
    return has_render;
}
