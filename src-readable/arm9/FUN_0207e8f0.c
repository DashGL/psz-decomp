// FUN_0207e8f0 - readable. matched: src/arm9/FUN_0207e8f0.c
/* Destroy a kind-38 cluster effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechFx38Cluster *TechFx38Cluster_DeletingDtor(TechFx38Cluster *effect)
{
    TechEffectBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
