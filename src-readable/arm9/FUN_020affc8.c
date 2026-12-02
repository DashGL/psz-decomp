// FUN_020affc8 - readable. matched: src/arm9/FUN_020affc8.c
/* Allocate and construct a shop scroll panel object using the supplied init argument. */
#include <psz_ui_v2.h>

void *ShopScrollPanel_Create(void *init_arg)
{
    void *panel = psz_new(SHOP_SCROLL_PANEL_BYTES);

    if (panel)
        panel = ShopScrollPanel_Ctor(panel, init_arg);
    return panel;
}
