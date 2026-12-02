// FUN_020bc5e8 - readable. matched: src/arm9/FUN_020bc5e8.c
/* Multiply *lhs by *rhs in rounded Q20.12 fixed-point arithmetic and return lhs. */
#include <psz_engine.h>

fx32 *Fx32_MulInPlace(fx32 *lhs, const fx32 *rhs)
{
    *lhs = ENGINE_FX_MUL_CALL(*lhs, *rhs);
    return lhs;
}
