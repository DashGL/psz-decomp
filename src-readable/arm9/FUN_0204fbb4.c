// FUN_0204fbb4 - readable. matched: src/arm9/FUN_0204fbb4.c
/* Return 1 when a MagHolder has a primary MagRender with a valid model ID (!= 0xffff). */
#include <psz_combat.h>

s32 MagHolder_HasPrimaryRender(MagHolder *holder)
{
    s32 has_render = 0;
    MagRender *render = holder->primary;

    if (render && render->model_id != MAG_RENDER_MODEL_NONE)
        has_render = 1;
    return has_render;
}
