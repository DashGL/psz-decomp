// FUN_0207e8e4 - readable. matched: src/arm9/FUN_0207e8e4.c
/* Destroy a kind-38 cluster effect without freeing its memory. */
#include <psz_menu_sys.h>

TechFx38Cluster *TechFx38Cluster_Dtor(TechFx38Cluster *effect)
{
    TechEffectBase_Dtor(effect);
    return effect;
}
