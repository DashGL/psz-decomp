// FUN_0207e06c - readable. matched: src/arm9/FUN_0207e06c.c
/* Apply a trail effect's stored color ID to its attached model if present. */
#include <psz_menu_sys.h>

void TechFx32Trail_ApplyColor(TechFx32Trail *trail)
{
    if (trail && trail->base.model_obj)
        TechModel_SetColor(trail->base.model_obj, trail->color_id);
}
