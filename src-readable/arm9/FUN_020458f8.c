// FUN_020458f8 - readable. matched: src/arm9/FUN_020458f8.c
// Compares all 4 bytes of two ItemIdKey descriptors in order and returns 1 if equal, 0 otherwise.

#include <psz_effect.h>

int ItemIdKey_Equals(const ItemIdKey *left, const ItemIdKey *right) {
    if (right->bytes[0] == left->bytes[0] && right->bytes[1] == left->bytes[1] &&
        right->bytes[2] == left->bytes[2] && right->bytes[3] == left->bytes[3])
        return 1;
    return 0;
}
