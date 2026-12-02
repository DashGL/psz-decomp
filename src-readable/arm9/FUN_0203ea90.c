// FUN_0203ea90 - readable. matched: src/arm9/FUN_0203ea90.c
// Maps player class_id + head_variant (or NPC class 14..18) to a model index in player_model.zarc (0..60).

#include <psz_player.h>

int PlayerAppearance_GetModelIndex(PlayerAppearance *app) {
    int index = -1;
    u32 class_id = app->class_id;
    if (class_id < PLAYER_CLASS_COUNT)
        index = 4 * class_id + app->head_variant;
    else if (class_id >= PLAYER_NPC_CLASS_MIN && class_id <= PLAYER_NPC_CLASS_MAX)
        index = class_id + 42;
    if (index >= 0 && index < PLAYER_MODEL_COUNT)
        return index;
    return 0;
}
