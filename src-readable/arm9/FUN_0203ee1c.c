// FUN_0203ee1c - readable. matched: src/arm9/FUN_0203ee1c.c
// Formats the NitroFS path for a player's weapon/PA animation NARC based on body size and gender.

#include <psz_player.h>

extern char g_PlayerPathScratch[];
extern const char DAT_020f8ac0[], DAT_020f8ac8[], DAT_020f8ad4[], DAT_020f8adc[];
extern const char DAT_020f8ae8[], DAT_020f8af0[], DAT_020f8afc[], DAT_020f8b04[];
extern const char *g_PlayerAnimNamesShortMale[];
extern const char *g_PlayerAnimNamesShortFem[];
extern const char *g_PlayerAnimNamesMale[];
extern const char *g_PlayerAnimNamesFemale[];

char *PlayerManager_FormatWeaponPAPath(void *unused, PlayerAppearance *app, int weapon_pa_idx) {
    if (weapon_pa_idx >= 0 && weapon_pa_idx < PLAYER_WEAPON_PA_COUNT) {
        if (app->body_type == 2 && app->race_body_flag == 0) {
            if (app->gender == 0) {
                PSZ_SNPrintf(g_PlayerPathScratch, PLAYER_PATH_BUF_SIZE, DAT_020f8ac8, g_PlayerAnimNamesShortMale[weapon_pa_idx], DAT_020f8ac0);
                return g_PlayerPathScratch;
            }
            PSZ_SNPrintf(g_PlayerPathScratch, PLAYER_PATH_BUF_SIZE, DAT_020f8adc, g_PlayerAnimNamesShortFem[weapon_pa_idx], DAT_020f8ad4);
            return g_PlayerPathScratch;
        }
        if (app->gender == 0) {
            PSZ_SNPrintf(g_PlayerPathScratch, PLAYER_PATH_BUF_SIZE, DAT_020f8af0, g_PlayerAnimNamesMale[weapon_pa_idx], DAT_020f8ae8);
            return g_PlayerPathScratch;
        }
        PSZ_SNPrintf(g_PlayerPathScratch, PLAYER_PATH_BUF_SIZE, DAT_020f8b04, g_PlayerAnimNamesFemale[weapon_pa_idx], DAT_020f8afc);
        return g_PlayerPathScratch;
    }
    return 0;
}
