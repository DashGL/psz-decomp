// FUN_02094ab8 - readable. matched: src/arm9/FUN_02094ab8.c
/* Construct a FieldPlayerActor, bind its four vtables, initialize sub-objects, and load default combat fields. */
#include <psz_ui_v6.h>

FieldPlayerActor *FieldPlayer_Ctor(FieldPlayerActor *player, s32 actor_arg_a, s32 actor_arg_b, void *init_ctx, s32 actor_arg_e)
{
    UiV6_FieldActorBaseCtor(player, actor_arg_a, actor_arg_b, init_ctx, actor_arg_e);
    UiV6_FieldPlayerSubCtor(&player->vt_sub_c);
    player->vt_main = g_FieldPlayerVtMain;
    player->vt_sub_a = g_FieldPlayerVtSubA;
    player->vt_sub_b = g_FieldPlayerVtSubB;
    player->vt_sub_c = g_FieldPlayerVtSubC;
    player->hitbox_ctrl = 0;
    UiV6_FieldPlayerColSubInit(player->col_shape);
    player->col_disable_timer = 0;
    player->idle_flags = 0;
    player->attack_cat = g_FieldPlayerDefaultAtk[2];
    player->attack_sub = g_FieldPlayerDefaultAtk[3];
    player->prev_pos = g_FieldPlayerDefaultPrevPos;
    return player;
}
