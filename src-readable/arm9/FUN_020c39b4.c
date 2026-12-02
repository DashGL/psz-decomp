// FUN_020c39b4 - readable. matched: src/arm9/FUN_020c39b4.c
/* Return the address of the buffer field inside TextCanvasHandle if initialized, else NULL. */
#include <psz_engine_ext.h>

u32 *TextCanvas_GetBufferIfReady(TextCanvasHandle *canvas)
{
    TextCanvasHandle *handle = canvas;

    if (TextCanvas_HasBuffer(handle) == 0)
        return 0;
    return &handle->buf_ptr;
}
