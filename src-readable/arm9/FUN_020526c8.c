// FUN_020526c8 - readable. matched: src/arm9/FUN_020526c8.c
/* Allocate and construct a BattleFxObj with its four setup pointers and two option bytes. */
#include <psz_gameplay_v3.h>

BattleFxObj *BattleFxObj_Create(void *arg_a, void *arg_b, void *arg_c, void *arg_d, u8 opt_e, u8 opt_f)
{
    BattleFxObj *fx = psz_new(sizeof(BattleFxObj));
    if (fx)
        fx = Gp3_BattleFxObjCtor(fx, arg_a, arg_b, arg_c, arg_d, opt_e, opt_f);
    return fx;
}
