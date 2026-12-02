// FUN_0203eac4 - readable. matched: src/arm9/FUN_0203eac4.c
// Computes the character texture palette index (0..44) from costume, hair, and skin colors.

#include <psz_player.h>

int PlayerAppearance_GetTexIndex(PlayerAppearance *app) {
    int result = 0;
    if (app->class_id < PLAYER_CLASS_COUNT)
        result = app->skin_tone + (5 * app->hair_color + 15 * app->costume_color);
    else if (PlayerAppearance_IsNPC(app) == 1)
        result = 0;
    if (result >= PLAYER_TEX_VARIANT_COUNT)
        result = 0;
    return result;
}
