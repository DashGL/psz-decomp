// FUN_0203eb00 - readable. matched: src/arm9/FUN_0203eb00.c
// Returns 1 if the appearance belongs to an NPC class (class_id 14..18), 0 otherwise.

#include <psz_player.h>

int PlayerAppearance_IsNPC(PlayerAppearance *app) {
    u8 class_id = app->class_id;
    return class_id >= PLAYER_NPC_CLASS_MIN && class_id <= PLAYER_NPC_CLASS_MAX;
}
