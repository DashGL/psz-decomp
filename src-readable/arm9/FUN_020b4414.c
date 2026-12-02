// FUN_020b4414 - readable. matched: src/arm9/FUN_020b4414.c
/* Allocate, construct, and initialize a drop-item visual effect object with its item and position. */
#include <psz_ui_v3.h>

DropItemFxObj *DropItemFx_Create(void *item, VecFx32 *pos, u32 category)
{
    DropItemFxObj *fx = psz_new(DROP_ITEM_FX_BYTES);

    if (fx)
        fx = DropItemFx_Ctor(fx);
    if (fx)
        DropItemFx_Init(fx, item, pos, category);
    return fx;
}
