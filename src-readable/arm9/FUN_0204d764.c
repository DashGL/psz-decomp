// FUN_0204d764 - readable. matched: src/arm9/FUN_0204d764.c
/* Bind a WeaponFxHolder to its owner WeaponActor and copy its 7-halfword request descriptor. */
#include <psz_combat.h>

void WeaponFxHolder_SetOwnerAndReq(WeaponFxHolder *holder, WeaponActor *owner, const WeaponFxReq *req)
{
    holder->owner = owner;
    holder->req.kind = req->kind;
    holder->req.sub_id = req->sub_id;
    holder->req.extra = req->extra;
}
