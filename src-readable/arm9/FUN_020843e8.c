// FUN_020843e8 - readable. matched: src/arm9/FUN_020843e8.c
/* Load the 4 item parameter .rel tables ("genprm", "proprm", "uniprm", "wpnprm")
 * via "item/%s.rel". */
#include <psz_core.h>

#define g_ItemParamNames    D_020fa934
#define kItemRelPathFmt     DAT_020fa944
extern const char *D_020fa934[4];
extern const char DAT_020fa944[];

void ItemParamDB_LoadAll(RelResourceSlot *slots)
{
    char path[32];
    int i;

    for (i = 0; i < 4; i++) {
        OS_SNPrintf(path, sizeof(path), kItemRelPathFmt, g_ItemParamNames[i]);
        RelResource_Load(&slots[i], path);
    }
}
