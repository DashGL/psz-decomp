// FUN_0206e874 - readable. matched: src/arm9/FUN_0206e874.c
/* Free the array buffer owned by a LevelTableBuf and clear both fields. */
#include <psz_field_ai.h>

u32 LevelTableBuf_Release(LevelTableBuf *buf)
{
    if (buf->data) {
        psz_delete_array(buf->data);
        buf->data = 0;
    }
    buf->entry_ptr = 0;
    return 0;
}
