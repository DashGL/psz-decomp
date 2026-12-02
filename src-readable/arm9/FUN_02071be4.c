// FUN_02071be4 - readable. matched: src/arm9/FUN_02071be4.c
/* Split a 0..9999 damage value into four decimal digits with -1 for leading blanks. */
#include <psz_action_ui.h>

void DamagePopup_SplitDigits(DamagePopupMgr *mgr, s16 *digits_out, int amount)
{
    int rem = amount;
    int place_div = 1000;
    int is_leading = 1;
    int pos;

    for (pos = 0; pos < DAMAGE_POPUP_DIGIT_COUNT; pos++) {
        s16 val;

        digits_out[pos] = rem / place_div;
        val = digits_out[pos];
        rem -= place_div * val;
        place_div /= 10;
        if (pos == 0) {
            if (val == 0)
                digits_out[pos] = DAMAGE_POPUP_DIGIT_BLANK;
            else
                is_leading = 0;
        } else if (pos == DAMAGE_POPUP_DIGIT_COUNT - 1 && amount == 0)
            digits_out[pos] = 0;
        else if (is_leading) {
            if (val == 0)
                digits_out[pos] = DAMAGE_POPUP_DIGIT_BLANK;
            else
                is_leading = 0;
        }
    }
}
