// FUN_0207d9e8 - readable. matched: src/arm9/FUN_0207d9e8.c
/* Update a kind-12/13 support aura and poll its readiness check while active. */
#include <psz_menu_sys.h>

int TechAura12_Update(TechAura12 *aura)
{
    int finished = TechAuraBase_Update(aura);
    if (!finished)
        TechEffectBase_IsReady(aura);
    return finished;
}
