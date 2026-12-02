// FUN_0204dd54 - readable. matched: src/arm9/FUN_0204dd54.c
/* Map a technique kind ID (1..22) to its paired category (0..10) and query the actor's tech level. */
#include <psz_stage_v4.h>

s32 BattleActor_GetTechCategoryLvl(s32 actor_id, u32 tech_kind)
{
    s32 level = 1;
    s32 tech_cat = STAGE_V4_HANDLE_NONE;
    BattleActorObjV4 *actor;
    switch (tech_kind) {
    case 1: case 2: tech_cat = 0; break;
    case 3: case 4: tech_cat = 1; break;
    case 5: case 6: tech_cat = 2; break;
    case 7: case 8: tech_cat = 3; break;
    case 9: case 10: tech_cat = 4; break;
    case 11: case 12: tech_cat = 5; break;
    case 13: case 14: tech_cat = 6; break;
    case 15: case 16: tech_cat = 7; break;
    case 17: case 18: tech_cat = 8; break;
    case 19: case 20: tech_cat = 9; break;
    case 21: case 22: tech_cat = 10; break;
    }
    actor = PartyMgr_GetMemberActorV4(actor_id);
    if (actor)
        level = CharStat_GetTechLevelV4(actor->tech_stats, tech_cat);
    return level;
}
