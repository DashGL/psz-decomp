// FUN_0204fa5c - readable. matched: src/arm9/FUN_0204fa5c.c
/* Invoke slot 1 (deleting destructor) on a MagRender vtable if the pointer is non-null. */
#include <psz_combat.h>

void MagRender_VirtualDelete(MagRender *render)
{
    if (render)
        MAG_RENDER_SAFE_DELETE(render);
}
