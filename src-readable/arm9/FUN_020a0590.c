// FUN_020a0590 - readable. matched: src/arm9/FUN_020a0590.c
/* Allocate and construct a stage switch panel object from its spawn descriptor. */
#include <psz_ui_v2.h>

void *StageSwitchPanel_Create(void *spawn_desc)
{
    void *panel = psz_new(STAGE_SWITCH_PANEL_BYTES);

    if (panel)
        panel = StageSwitchPanel_Ctor(panel, spawn_desc);
    return panel;
}
