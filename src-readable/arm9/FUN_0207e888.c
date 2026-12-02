// FUN_0207e888 - readable. matched: src/arm9/FUN_0207e888.c
/* Construct a kind-38 cluster effect, resetting its embedded sub-request and nine slots. */
#include <psz_menu_sys.h>

TechFx38Cluster *TechFx38Cluster_Ctor(TechFx38Cluster *cluster)
{
    s32 slot_idx;
    TechEffectBase_Ctor(cluster);
    cluster->base.vtable = g_TechFx38ClusterVtable;
    TechRequest_Reset(&cluster->sub_req);
    cluster->active_count = 0;
    cluster->state_a = 0;
    cluster->state_b = 0;
    cluster->state_c = 0;
    cluster->state_d = 0;
    cluster->state_e = 0;
    cluster->state_f = 0;
    for (slot_idx = 0; slot_idx < TECH_CLUSTER_SLOT_COUNT; slot_idx++)
        cluster->slots[slot_idx] = 0;
    return cluster;
}
