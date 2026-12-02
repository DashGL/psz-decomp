// FUN_02051c70 - readable. matched: src/arm9/FUN_02051c70.c
/* Reset all thirteen display layer hardware configuration controllers to their defaults. */
#include <psz_gameplay_v5.h>

void DisplayLayers_ResetAll(void)
{
    Display_ResetLayer00();
    Display_ResetLayer01();
    Display_ResetLayer02();
    Display_ResetLayer03();
    Display_ResetLayer04();
    Display_ResetLayer05();
    Display_ResetLayer06();
    Display_ResetLayer09();
    Display_ResetLayer10();
    Display_ResetLayer11();
    Display_ResetLayer12();
    Display_ResetLayer07();
    Display_ResetLayer08();
}
