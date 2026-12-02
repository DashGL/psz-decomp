// FUN_0205012c - readable. matched: src/arm9/FUN_0205012c.c
/* Zero all 6 words of a CallbackInitData block. */
#include <psz_combat.h>

void CallbackObj_ClearInitData(CallbackInitData *init_data)
{
    init_data->words[0] = 0;
    init_data->words[1] = 0;
    init_data->words[2] = 0;
    init_data->words[3] = 0;
    init_data->words[4] = 0;
    init_data->words[5] = 0;
}
