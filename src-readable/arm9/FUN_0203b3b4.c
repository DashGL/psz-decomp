// FUN_0203b3b4 - readable. matched: src/arm9/FUN_0203b3b4.c
/* Allocate a standard PlayerActor callback object bound to the shared handler entry. */
#include <psz_player.h>

extern u8 g_PlayerCallbackEntry[];

void *PlayerActor_CreateCallback(void *actor_ctx)
{
    return CallbackObj_Create(PLAYER_CALLBACK_KIND_STD, g_PlayerCallbackEntry, actor_ctx, 0);
}
