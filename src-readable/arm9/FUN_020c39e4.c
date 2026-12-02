// FUN_020c39e4 - readable. matched: src/arm9/FUN_020c39e4.c
/* Return 1 if the TextCanvasHandle's buffer pointer field is non-zero, else 0. */
#include <psz_engine_ext.h>

u32 TextCanvas_HasBuffer(TextCanvasHandle *canvas)
{
    if (canvas->buf_ptr)
        return 1;
    return 0;
}
