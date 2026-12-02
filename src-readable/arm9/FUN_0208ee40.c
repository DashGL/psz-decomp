// FUN_0208ee40 - readable. matched: src/arm9/FUN_0208ee40.c
/* Construct a StageSwitch, bind its state pointer, and publish its room tag for kinds 0..1. */
#include <psz_net.h>

extern u8 g_StageSwitchVtable[];
extern u32 g_StageSwitchTagTable[];

StageSwitch *StageSwitch_Ctor(StageSwitch *sw, void *init_rec)
{
    s32 switch_kind;

    StageObjBase_Ctor(sw, init_rec, STAGE_SWITCH_OBJ_TYPE);
    sw->vtable = g_StageSwitchVtable;
    sw->kind_ptr = sw->init_rec->desc_ptr;
    sw->state_ptr = StageObj_ResolveStatePtr(sw);
    switch_kind = *sw->kind_ptr;
    if (switch_kind >= 0 && switch_kind < NET_SWITCH_TAG_COUNT)
        g_StageSwitchTagTable[switch_kind] = sw->init_rec->room_tag;
    return sw;
}
