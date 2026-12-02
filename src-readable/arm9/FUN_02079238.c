// FUN_02079238 - readable. matched: src/arm9/FUN_02079238.c
/* Clamp a non-negative integer and split it into 10 base-10 HUD digits with optional zero-padding. */
#include <psz_quest_data.h>

void QuestHud_FormatDigits(void *hud, s16 *out_digits, int number, int zero_pad)
{
    int digit_idx;

    if (number > QUEST_DIGIT_MAX_VALUE)
        number = QUEST_DIGIT_MAX_VALUE;
    if (number < 0)
        number = 0;
    digit_idx = QUEST_DIGIT_COUNT - 1;
    while (number) {
        int quot = number / QUEST_ID_DIGIT_BASE;
        out_digits[digit_idx] = number - quot * QUEST_ID_DIGIT_BASE;
        number = quot;
        digit_idx--;
    }
    if (digit_idx == QUEST_DIGIT_COUNT - 1) {
        out_digits[digit_idx] = 0;
        digit_idx--;
    }
    if (zero_pad)
        for (; digit_idx >= 0; digit_idx--)
            out_digits[digit_idx] = 0;
    else
        for (; digit_idx >= 0; digit_idx--)
            out_digits[digit_idx] = QUEST_DIGIT_BLANK;
}
