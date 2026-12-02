// FUN_02050018 - readable. matched: src/arm9/FUN_02050018.c
/* Allocate, construct, and initialize a CallbackFx object with its handler and payload. */
#include <psz_gameplay_v3.h>

CallbackFxObj *CallbackFx_Create(u32 mode, CallbackFxHandler handler, void *ctx, u32 arg)
{
    CallbackFxObj *fx = psz_new(sizeof(CallbackFxObj));
    if (fx)
        fx = CallbackFx_Ctor(fx);
    if (fx)
        CallbackFx_Init(fx, mode, handler, ctx, arg);
    return fx;
}
