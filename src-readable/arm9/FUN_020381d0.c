// FUN_020381d0 - readable. matched: src/arm9/FUN_020381d0.c
/* Run four-stage entity reset: unhook, release, seed template record, and register. */
#include <psz_game_v6.h>

void EntityObj_ResetAndSeedTemplate(G6EntitySetupObj *entity, u32 *tmpl_data)
{
    EntityObj_Unhook(entity);
    EntityObj_Release(entity);
    EntityObj_SeedTemplate(&entity->template_slot, tmpl_data);
    EntityObj_Register(entity, 0);
}
