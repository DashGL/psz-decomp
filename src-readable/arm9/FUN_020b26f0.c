// FUN_020b26f0 - readable. matched: src/arm9/FUN_020b26f0.c
/* Free the room generator's expansion queue and room table buffers and clear both pointers. */
#include <psz_ui_v2.h>

RoomGenerator *RoomGenerator_FreeBuffers(RoomGenerator *gen)
{
    void *buf = gen->queue_buf;

    if (buf) {
        UI_DELETE_PLAIN(buf);
        gen->queue_buf = 0;
    }
    buf = gen->table_buf;
    if (buf) {
        UI_DELETE_PLAIN(buf);
        gen->table_buf = 0;
    }
    return gen;
}
