// FUN_020a75c4 - readable. matched: src/arm9/FUN_020a75c4.c
/* Release a visual-chat drawing canvas allocation and return its pointer. */
#include <psz_hud_sys.h>

DrawCanvas *DrawCanvas_Delete(DrawCanvas *canvas)
{
    psz_delete(canvas);
    return canvas;
}
