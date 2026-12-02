// FUN_02076650 - readable. matched: src/arm9/FUN_02076650.c
/* Construct a type-3 field door/gimmick object, initializing its four condition slots and initial mode. */
#include <psz_game_v6.h>

G6FieldDoorObj *FieldDoor_Ctor(G6FieldDoorObj *door, void *source_desc)
{
    s32 init_mode;

    FieldObj_BaseCtor(door, source_desc, 3);
    FieldDoorSub_Ctor(&door->vtable_sub, FieldObj_GetOwnerId(door), 0);
    door->vtable_main = g_FieldDoorVtblMain;
    door->vtable_sub = g_FieldDoorVtblSub;
    door->params = door->source->param_ptr;
    door->owner_link = FieldObj_GetLinkHandle(door);
    door->area_flag = 0;
    door->active_flag = 0;
    door->door_flags = 0;
    FieldCond_Init(door->cond_a, door->params->slot_a, 0, 1);
    FieldCond_Init(door->cond_b, door->params->slot_b, 1, 0);
    FieldCond_Init(door->cond_c, door->params->slot_c, 1, 1);
    FieldCond_Init(door->cond_d, door->params->slot_d, 1, 1);
    door->sub_handle = -1;
    door->area_flag = G6_AS_U8(StageData_GetAreaFlag(1));
    FieldObj_BindModelParam(FieldObj_GetOwnerId(door), door->params->model_param);
    door->active_flag = door->params->active_flag;
    if (!door->active_flag) {
        FieldObj_SetDisabled(door);
        door->door_flags |= 2;
    }
    init_mode = 3;
    if (door->source->init_mode == 1) {
        init_mode = 2;
        FieldObj_SetInitialOpen(door);
    }
    door->state_a = 0;
    door->state_mode = G6_AS_S16(init_mode);
    return door;
}
