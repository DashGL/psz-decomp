// FUN_020a0634 - readable. matched: src/arm9/FUN_020a0634.c
/* Destroy the three switch panel child slots and stage base in reverse layout order. */
#include <psz_ui_v2.h>

StageSwitchPanel *StageSwitchPanel_Dtor(StageSwitchPanel *panel)
{
    StageObjChild_Dtor(&panel->slot_c);
    StageObjChild_Dtor(&panel->slot_b);
    StageObjChild_Dtor(&panel->slot_a);
    StageObjBase_Dtor(panel);
    return panel;
}
