// FUN_02046ca4 - readable. matched: src/arm9/FUN_02046ca4.c
/* Clone a tech spawn request, fill missing bank/duration fields from effect metadata, and spawn it. */
#include <psz_stage_v4.h>

void *TechEffect_CreateFromRequest(const TechSpawnReqV4 *src_req, s32 spawn_a, s32 spawn_b)
{
    TechSpawnReqV4 req;
    TechEffectMetaV4 meta;
    TechReq_InitFromSrcV4(&req, src_req);
    EffectIdDB_GetMetaV4(&meta, src_req->effect_id);
    req.flags = meta.flags;
    if (req.bank_a < 0)
        req.bank_a = meta.bank_a;
    if (req.bank_b < 0)
        req.bank_b = meta.bank_b;
    if (req.duration <= 0)
        req.duration = meta.duration;
    req.owner_id = PartyMgr_GetActiveAreaIdV4();
    return AuraFxSlotSet_CreateV4(&req, spawn_a, spawn_b);
}
