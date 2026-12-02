// FUN_020877fc - readable. matched: src/arm9/FUN_020877fc.c
/* Allocate, construct, and initialize a 0x18c-byte SaveSlotView instance. */
#include <psz_save.h>

SaveSlotView *SaveSlotView_Create(s32 param_a, s32 param_b, s32 param_c)
{
    SaveSlotView *view = psz_new(SAVE_SLOT_VIEW_SIZE);

    if (view)
        view = SaveSlotView_Ctor(view);
    if (view)
        SaveSlotView_Init(view, param_a, param_b, param_c);
    return view;
}
