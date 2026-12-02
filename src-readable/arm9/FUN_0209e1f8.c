// FUN_0209e1f8 - readable. matched: src/arm9/FUN_0209e1f8.c
/* Unregister the text table slot, delete its array buffer, clear its index pointer, and return self. */
#include <psz_net_ext.h>

TextTableObj *TextTable_Dtor(TextTableObj *table_obj)
{
    Rel_UnregisterSlot(table_obj);
    if (table_obj->text_buf) {
        psz_delete_array(table_obj->text_buf);
        table_obj->text_buf = 0;
    }
    table_obj->index_ptr = 0;
    return table_obj;
}
