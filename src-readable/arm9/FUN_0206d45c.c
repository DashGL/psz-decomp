// FUN_0206d45c - readable. matched: src/arm9/FUN_0206d45c.c
/* Return 1 when an AreaKey is valid and selects return block 3. */
#include <psz_field_ai.h>

int AreaKey_IsReturn(const AreaKey *key)
{
    if (AreaKey_IsValid(key)) {
        if (key->block_id == AREA_BLOCK_RETURN)
            return 1;
        return 0;
    }
    return 0;
}
