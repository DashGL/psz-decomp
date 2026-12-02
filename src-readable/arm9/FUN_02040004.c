// FUN_02040004 - readable. matched: src/arm9/FUN_02040004.c
/* Return the +0x30 configuration word from the mounted EnemyAssetHeader for enemy_id. */
#include <psz_enemy.h>

u32 EnemyResourceCache_GetHeaderParam(EnemyResourceCache *cache, int enemy_id)
{
    return EnemyResourceCache_GetHeader(cache, enemy_id)->config_word;
}
