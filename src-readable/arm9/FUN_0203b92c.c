// FUN_0203b92c - readable. matched: src/arm9/FUN_0203b92c.c
/* Stop, destroy, and clear the active aura effect attached to a PlayerActor. */
#include <psz_player.h>

void PlayerActor_ClearAuraFx(PlayerActor *actor)
{
    if (actor->aura_fx) {
        AuraFx_Stop(actor->aura_fx, 0, 0, 0);
        AuraFx_Destroy(actor->aura_fx);
        actor->aura_fx = 0;
    }
}
