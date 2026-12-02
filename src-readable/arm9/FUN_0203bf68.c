// FUN_0203bf68 - readable. matched: src/arm9/FUN_0203bf68.c
/* Return 1 when vtable slot 52 reports a valid action slot (not ~0u). */
#include <psz_player.h>

int PlayerActor_HasActionSlot(PlayerActor *actor)
{
    PlayerActorVtable *vtbl = actor->vtable;

    return vtbl->get_action_slot(actor) != PLAYER_ACTION_SLOT_NONE;
}
