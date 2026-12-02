// FUN_020309e0 - readable. matched: src/arm9/FUN_020309e0.c
/* Construct the area flag manager with primary (20-row) and secondary (4-row) banks. */
#include <psz_stage_v2.h>

AreaFlagMgr *AreaFlagMgr_Ctor(AreaFlagMgr *mgr)
{
    AreaFlagBank *bank;
    mgr->primary = 0;
    mgr->secondary = 0;
    bank = psz_new(AREA_FLAG_BANK_SIZE);
    if (bank)
        bank = AreaFlagBank_Init(bank, AREA_FLAG_PRIMARY_ROWS, 1);
    mgr->primary = bank;
    bank = psz_new(AREA_FLAG_BANK_SIZE);
    if (bank)
        bank = AreaFlagBank_Init(bank, AREA_FLAG_SECONDARY_ROWS, 0);
    mgr->secondary = bank;
    g_AreaFlagSystem.manager = mgr;
    return mgr;
}
