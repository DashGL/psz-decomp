// FUN_0208782c - readable. matched: src/arm9/FUN_0208782c.c
/* Construct a derived field enemy base object, zeroing its runtime counters and setting capacity 128. */
#include <psz_gameplay_v5.h>

FieldEnemyBase *FieldEnemyBase_Ctor(FieldEnemyBase *enemy)
{
    FieldEnemy_InitBase(enemy);
    enemy->vtable = g_FieldEnemyBaseVtable;
    enemy->counters_a[0] = 0;
    enemy->counters_a[1] = 0;
    enemy->counters_a[2] = 0;
    enemy->counters_a[3] = 0;
    enemy->counters_a[4] = 0;
    enemy->counters_a[5] = 0;
    enemy->counters_a[6] = 0;
    enemy->counters_a[7] = 0;
    enemy->counters_a[8] = 0;
    enemy->counters_a[9] = 0;
    enemy->counters_b[0] = 0;
    enemy->counters_b[1] = 0;
    enemy->counters_b[2] = 0;
    enemy->counters_b[3] = 0;
    enemy->state_zero = 0;
    enemy->capacity = FIELD_ENEMY_DEFAULT_CAP;
    enemy->counters_c[0] = 0;
    enemy->counters_c[1] = 0;
    enemy->counters_c[2] = 0;
    enemy->counters_c[3] = 0;
    enemy->counters_c[4] = 0;
    enemy->counters_c[5] = 0;
    enemy->counters_c[6] = 0;
    enemy->counters_c[7] = 0;
    enemy->counters_c[8] = 0;
    return enemy;
}
