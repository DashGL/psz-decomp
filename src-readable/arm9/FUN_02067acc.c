// FUN_02067acc - readable. matched: src/arm9/FUN_02067acc.c
/* Initialize the ARM9 hardware exception vector and install the NitroSDK exception handler. */
#include <psz_nitro_arm_v2.h>

void OS_InitException(void)
{
    u32 existing_vec = OS_EXCP_VECTOR_WORD;

    if (existing_vec >= OS_EXCP_RANGE_LO && existing_vec < OS_EXCP_RANGE_HI)
        g_OSExceptionState.saved_vector = existing_vec;
    else
        g_OSExceptionState.saved_vector = 0;

    if (!g_OSExceptionState.saved_vector) {
        OS_EXCP_VECTOR_WORD = OS_EXCP_HANDLER_ADDR;
        g_OSDtcmExceptionTable[OS_DTCM_EXCP_HANDLER_INDEX] = OS_EXCP_HANDLER_ADDR;
    }
    g_OSExceptionState.user_arg = 0;
}
