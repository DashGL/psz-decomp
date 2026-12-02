// FUN_02045848 - readable. matched: src/arm9/FUN_02045848.c
// Marks a 4-byte ItemIdKey as empty by writing 0xff to each byte in order.

#include <psz_effect.h>

void ItemIdKey_Clear(ItemIdKey *key) {
    key->bytes[0] = 0xff;
    key->bytes[1] = 0xff;
    key->bytes[2] = 0xff;
    key->bytes[3] = 0xff;
}
