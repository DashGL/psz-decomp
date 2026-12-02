// FUN_02046390 - readable. matched: src/arm9/FUN_02046390.c
// Reads an element RGB555 color entry from the 9-entry g_ElementColorTable.

#include <psz_effect.h>

extern const ElementColorTable g_ElementColorTable;

void ElementColor_GetByIndex(u16 *out_color, u32 index) {
    ElementColorTable table = g_ElementColorTable;
    *out_color = table.entries[index];
}
