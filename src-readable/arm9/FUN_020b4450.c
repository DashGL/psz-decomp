// FUN_020b4450 - readable. matched: src/arm9/FUN_020b4450.c
/* Install the drop-item FX vtable and zero-initialize its effect pointer, category, and state. */
#include <psz_ui_v3.h>

DropItemFxObj *DropItemFx_Ctor(void *mem)
{
    DropItemFxObj *fx = mem;

    fx->vtable = g_DropItemFxVtable;
    fx->effect = 0;
    fx->category = 0;
    fx->state_word = 0;
    return fx;
}
