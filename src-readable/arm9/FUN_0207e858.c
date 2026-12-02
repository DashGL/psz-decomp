// FUN_0207e858 - readable. matched: src/arm9/FUN_0207e858.c
/* Allocate, construct, and initialize a kind-38 multi-slot cluster effect. */
#include <psz_menu_sys.h>

TechFx38Cluster *TechFx38Cluster_Create(s32 req_arg, s32 level_arg, s32 extra_arg)
{
    TechFx38Cluster *effect = psz_new(TECH_FX38_CLUSTER_ALLOC_SIZE);
    if (effect)
        effect = TechFx38Cluster_Ctor(effect);
    if (effect)
        TechFx38Cluster_Init(effect, req_arg, level_arg, extra_arg);
    return effect;
}
