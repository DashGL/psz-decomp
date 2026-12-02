// FUN_020acd18 - readable. matched: src/arm9/FUN_020acd18.c
/* Map 8-way D-pad direction codes (1..8) into an actor's movement angle and advance its motion step. */
#include <psz_ui_v6.h>

void FieldActor_ApplyDpadMoveAngle(FieldEnemyColObj *actor)
{
    switch (actor->dpad_dir) {
    case DPAD_DIR_UP:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x40, 0);
        break;
    case DPAD_DIR_UP_RIGHT:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x10, 0x40);
        break;
    case DPAD_DIR_RIGHT:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x10, 0);
        break;
    case DPAD_DIR_DOWN_RIGHT:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x10, 0x80);
        break;
    case DPAD_DIR_DOWN:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x80, 0);
        break;
    case DPAD_DIR_DOWN_LEFT:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x20, 0x80);
        break;
    case DPAD_DIR_LEFT:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x20, 0);
        break;
    case DPAD_DIR_UP_LEFT:
        actor->move_angle = UiV6_ActorCalcMoveAngle(actor, 0x20, 0x40);
        break;
    }
    UiV6_FieldActorStepMove(actor);
}
