// FUN_020af5d8 - readable. matched: src/arm9/FUN_020af5d8.c
/* Allocate, construct, and initialize a 0x110-byte shop UI widget instance. */
#include <psz_shop_ui.h>

u32 *ShopWidget_Create(int init_a, int init_b)
{
    u32 *widget = psz_new(SHOP_WIDGET_ALLOC_BYTES);

    if (widget)
        widget = ShopWidget_Ctor(widget);
    if (widget)
        ShopWidget_Init(widget, init_a, init_b);
    return widget;
}
