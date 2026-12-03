// FUN_020eaebc - readable. matched: src/arm9/FUN_020eaebc.c
/* Register all static game data descriptors at startup. */
#include "psz_arm9_final_d.h"

void FdDesc_InitAllTables(void)
{
    FdDesc_RegisterEntry(FdDesc_Slot00, FdDesc_Def00, 4, 7, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot01, FdDesc_Def01, 2, 1, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot02, FdDesc_Def02, 2, 4, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot03, FdDesc_Def03, 3, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot04, FdDesc_Def04, 2, 1, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot05, FdDesc_Def05, 4, 4, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot06, FdDesc_Def06, 3, 1, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot07, FdDesc_Def07, 3, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot08, FdDesc_Def08, 3, 7, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot09, FdDesc_Def09, 1, 0, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot10, FdDesc_Def10, 4, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot11, FdDesc_Def11, 6, 7, 0, 1);
    FdDesc_RegisterEntry(FdDesc_Slot12, FdDesc_Def12, 7, 5, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot13, FdDesc_Def13, 2, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot14, FdDesc_Def14, 6, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot15, FdDesc_Def15, 2, 5, 0, 7);
    FdDesc_RegisterEntry(FdDesc_Slot16, FdDesc_Def16, 5, 5, 0, 1);
    FdDesc_RegisterEntry(FdDesc_Slot17, FdDesc_Def17, 4, 7, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot18, FdDesc_Def18, 5, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot19, FdDesc_Def19, 5, 0, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot20, FdDesc_Def20, 4, 1, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot21, FdDesc_Def21, 5, 5, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot22, FdDesc_Def22, 3, 1, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot23, FdDesc_Def23, 4, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot24, FdDesc_Def24, 3, 5, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot25, FdDesc_Def25, 2, 5, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot26, FdDesc_Def26, 2, 7, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot27, FdDesc_Def27, 1, 4, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot28, FdDesc_Def28, 3, 1, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot29, FdDesc_Def29, 2, 1, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot30, FdDesc_Def30, 8, 5, 0, 1);
    FdDesc_RegisterEntry(FdDesc_Slot31, FdDesc_Def31, 5, 5, 1, 1);
    FdDesc_RegisterEntry(FdDesc_Slot32, FdDesc_Def32, 6, 5, 0, 1);
    FdDesc_RegisterEntry(FdDesc_Slot33, FdDesc_Def33, 6, 4, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot34, FdDesc_Def34, 2, 4, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot35, FdDesc_Def35, 1, 0, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot36, FdDesc_Def36, 3, 4, -1, 0);
    FdDesc_RegisterEntry(FdDesc_Slot37, FdDesc_Def37, 2, 1, 2, 1);
    FdDesc_RegisterEntry(FdDesc_Slot38, FdDesc_Def38, 1, 4, -1, 0);
}
