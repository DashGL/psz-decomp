// FUN_020aff2c - readable. matched: src/arm9/FUN_020aff2c.c
/* Release the shop scroll log row buffer if allocated and free the log object. */
#include <psz_ui_v2.h>

ShopScrollLog *ShopScrollLog_Delete(ShopScrollLog *scroll_log)
{
    scroll_log->vtable = g_ShopScrollLogVtable;
    if (scroll_log->row_buf)
        psz_delete_buf(scroll_log->row_buf);
    psz_delete(scroll_log);
    return scroll_log;
}
