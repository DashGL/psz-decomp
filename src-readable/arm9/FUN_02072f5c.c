// FUN_02072f5c - readable. matched: src/arm9/FUN_02072f5c.c
/* Zero every field of a 16-byte UI synchronization header. */
#include <psz_action_ui.h>

void UiSyncHeader_Reset(UiSyncHeader16 *hdr)
{
    hdr->byte_0 = 0;
    hdr->byte_1 = 0;
    hdr->byte_2 = 0;
    hdr->byte_3 = 0;
    hdr->word_4 = 0;
    hdr->word_8 = 0;
    hdr->half_c = 0;
    hdr->byte_e = 0;
    hdr->byte_f = 0;
}
