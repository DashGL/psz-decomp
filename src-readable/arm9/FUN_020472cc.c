// FUN_020472cc - readable. matched: src/arm9/FUN_020472cc.c
/* Merge effect metadata flags and default bank/duration fields into an existing tech spawn request. */
#include <psz_stage_v4.h>

void TechSpawnReq_ApplyMetaDefaults(TechSpawnReqV4 *req, s32 effect_id)
{
    TechEffectMetaV4 meta;
    EffectIdDB_GetMetaV4(&meta, effect_id);
    req->flags = meta.flags | (req->flags & ~STAGE_FX_FLAG_LOCKED);
    if (req->bank_a < 0)
        req->bank_a = meta.bank_a;
    if (req->bank_b < 0)
        req->bank_b = meta.bank_b;
    if (req->duration <= 0)
        req->duration = meta.duration;
}
