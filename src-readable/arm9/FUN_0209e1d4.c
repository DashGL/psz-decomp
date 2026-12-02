// FUN_0209e1d4 - readable. matched: src/arm9/FUN_0209e1d4.c
/* Zero-initialize a text table handle and start its asynchronous resource load. */
#include <psz_ui_v3.h>

TextTable *TextTable_Ctor(TextTable *table, const char *path)
{
    table->load_handle = 0;
    table->entry_data = 0;
    table->aux_a = 0;
    table->aux_b = 0;
    table->load_handle = AsyncRes_RequestLoad(path, TextTable_OnLoaded, table, TEXT_TABLE_LOAD_FLAGS);
    return table;
}
