// FUN_020afeac - readable. matched: src/arm9/FUN_020afeac.c
/* Zero-fill a 28-word ShopStateArray and return the array pointer. */
#include <psz_shop_ui.h>

ShopStateArray *ShopStateArray_Clear(ShopStateArray *arr)
{
    ShopUi_ZeroBytes(arr, SHOP_STATE_ARRAY_BYTES);
    return arr;
}
