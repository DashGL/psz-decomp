// FUN_020aff10 - readable. matched: src/arm9/FUN_020aff10.c
/* Release the shop scroll log row buffer if allocated without freeing the log object. */
#include <psz_ui_v2.h>

ShopScrollLog *ShopScrollLog_Dtor(ShopScrollLog *scroll_log)
{
    scroll_log->vtable = g_ShopScrollLogVtable;
    if (scroll_log->row_buf)
        psz_delete_buf(scroll_log->row_buf);
    return scroll_log;
}
