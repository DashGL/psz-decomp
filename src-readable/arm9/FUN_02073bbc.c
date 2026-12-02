// FUN_02073bbc - readable. matched: src/arm9/FUN_02073bbc.c
/* Record the magnitude and mode of a negative network error when the mode is recordable. */
#include <psz_action_ui.h>

void NetSession_RecordError(int err_code, u32 err_mode)
{
    int should_record;

    switch (err_mode) {
    case 0:
    case 1:
        should_record = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        should_record = 1;
        break;
    default:
        should_record = 1;
        break;
    }
    if (should_record == 1 && err_code < 0) {
        g_NetSessionErr[0].last_error_code = -err_code;
        g_NetSessionErr[0].last_error_mode = err_mode;
    }
}
