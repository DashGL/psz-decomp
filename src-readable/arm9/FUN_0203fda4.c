// FUN_0203fda4 - readable. matched: src/arm9/FUN_0203fda4.c
/* Construct an EnemySubResource by resetting its 7 handle slots to invalid. */
#include <psz_enemy.h>

EnemySubResource *EnemySubResource_Ctor(EnemySubResource *sub)
{
    ResourceHandleSet_Init(sub->handles);
    return sub;
}
