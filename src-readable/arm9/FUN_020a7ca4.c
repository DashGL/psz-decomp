// FUN_020a7ca4 - readable. matched: src/arm9/FUN_020a7ca4.c
//
// Evaluates Mag evolution across tiers 1..4 by ranking Power, Guard, Hit,
// and Mind stats to pick the evolved Mag form ID, clearing the evolution
// pending flag on tier-4 promotion.

#include "psz_arm9_final_c.h"

int Mag_CheckEvolution(FcMagItem *mag)
{
    int evolved = 0;
    int form, stage;
    int first_pow, first_grd, first_hit, first_mnd;
    int second_pow, second_grd, second_hit, second_mnd;
    int stat_pow, stat_grd, stat_hit, stat_mnd;
    int prev_form, total_lv, next_form;
    int *words = mag->words;

    total_lv = FC_MagGetLevel(mag);
    prev_form = mag->bytes[3];
    form = prev_form;
    stage = FC_MagGetStage(prev_form);

    if (stage == 3 && total_lv < 60) {
        stage = 2;
        if (prev_form == 9)
            form = 1;
        if (prev_form == 10)
            form = 2;
        if (prev_form == 11)
            form = 3;
        if (prev_form == 12)
            form = 4;
    }
    if (stage == 4 && (((words[2] & FC_AS_INT(0x80000000)) >> 31) & 1))
        stage = 3;

    stat_pow = (words[1] & (0x7f << 18)) >> 18;
    stat_grd = (words[1] & (0x7f << 11)) >> 11;
    stat_hit = (words[1] & (0x7f << 4)) >> 4;
    stat_mnd = (words[2] & (0x7f << 24)) >> 24;

    first_grd = 0;
    first_pow = 0;
    first_hit = 0;
    first_mnd = 0;
    if (stat_pow > stat_grd && stat_pow > stat_hit && stat_pow > stat_mnd) {
        first_pow = 1;
        stat_pow = 0;
    } else if (stat_grd > stat_pow && stat_grd > stat_hit && stat_grd > stat_mnd) {
        first_grd = 1;
        stat_grd = 0;
    } else if (stat_hit > stat_pow && stat_hit > stat_grd && stat_hit > stat_mnd) {
        first_hit = 1;
        stat_hit = 0;
    } else if (stat_mnd > stat_pow && stat_mnd > stat_grd && stat_mnd > stat_hit) {
        first_mnd = 1;
        stat_mnd = 0;
    }

    second_pow = 0;
    second_grd = 0;
    second_hit = 0;
    second_mnd = 0;
    if (!first_pow && stat_pow > stat_grd && stat_pow > stat_hit && stat_pow > stat_mnd)
        second_pow = 1;
    else if (!first_grd && stat_grd > stat_pow && stat_grd > stat_hit && stat_grd > stat_mnd)
        second_grd = 1;
    else if (!first_hit && stat_hit > stat_pow && stat_hit > stat_grd && stat_hit > stat_mnd)
        second_hit = 1;
    else if (!first_mnd && stat_mnd > stat_pow && stat_mnd > stat_grd && stat_mnd > stat_hit)
        second_mnd = 1;

    next_form = 33;
    if (FC_MagCanEvolveNow(mag)) {
        evolved = 1;
        switch (stage) {
        case 1:
            if (first_pow)
                next_form = 1;
            else if (first_grd)
                next_form = 2;
            else if (first_hit)
                next_form = 3;
            else if (first_mnd)
                next_form = 4;
            else
                evolved = 0;
            break;
        case 2:
            switch (form) {
            case 1:
                if (first_pow) {
                    if (stat_grd == 0 && stat_hit == 0 && stat_mnd == 0)
                        next_form = 9;
                    else
                        next_form = 5;
                } else if (first_grd)
                    next_form = 6;
                else if (first_hit)
                    next_form = 7;
                else if (first_mnd)
                    next_form = 8;
                else
                    evolved = 0;
                break;
            case 2:
                if (first_pow)
                    next_form = 5;
                else if (first_grd) {
                    if (stat_pow == 0 && stat_hit == 0 && stat_mnd == 0)
                        next_form = 10;
                    else
                        next_form = 6;
                } else if (first_hit)
                    next_form = 7;
                else if (first_mnd)
                    next_form = 8;
                else
                    evolved = 0;
                break;
            case 3:
                if (first_pow)
                    next_form = 5;
                else if (first_grd)
                    next_form = 6;
                else if (first_hit) {
                    if (stat_pow == 0 && stat_grd == 0 && stat_mnd == 0)
                        next_form = 11;
                    else
                        next_form = 7;
                } else if (first_mnd)
                    next_form = 8;
                else
                    evolved = 0;
                break;
            case 4:
                if (first_pow)
                    next_form = 5;
                else if (first_grd)
                    next_form = 6;
                else if (first_hit)
                    next_form = 7;
                else if (first_mnd) {
                    if (stat_pow == 0 && stat_grd == 0 && stat_hit == 0)
                        next_form = 12;
                    else
                        next_form = 8;
                } else
                    evolved = 0;
                break;
            default:
                evolved = 0;
                break;
            }
            break;
        case 3:
            if (first_pow) {
                if (second_pow)
                    evolved = 0;
                else if (second_grd)
                    next_form = 13;
                else if (second_hit)
                    next_form = 14;
                else if (second_mnd)
                    next_form = 15;
                else
                    evolved = 0;
            } else if (first_grd) {
                if (second_pow)
                    next_form = 16;
                else if (second_grd)
                    evolved = 0;
                else if (second_hit)
                    next_form = 17;
                else if (second_mnd)
                    next_form = 18;
                else
                    evolved = 0;
            } else if (first_hit) {
                if (second_pow)
                    next_form = 19;
                else if (second_grd)
                    next_form = 20;
                else if (second_hit)
                    evolved = 0;
                else if (second_mnd)
                    next_form = 21;
                else
                    evolved = 0;
            } else if (first_mnd) {
                if (second_pow)
                    next_form = 22;
                else if (second_grd)
                    next_form = 23;
                else if (second_hit)
                    next_form = 24;
                else if (second_mnd)
                    evolved = 0;
                else
                    evolved = 0;
            } else
                evolved = 0;
            break;
        case 4:
            evolved = 0;
            break;
        case 5:
            evolved = 0;
            break;
        default:
            words[1] &= ~(0x7f << 18);
            words[1] &= ~(0x7f << 11);
            words[1] &= ~(0x7f << 4);
            words[2] &= ~(0x7f << 24);
            words[1] &= ~(0x7f << 25);
            words[1] &= ~0xf;
            words[2] &= ~(0xf << 20);
            words[2] &= ~(0xf << 16);
            words[2] &= ~(0xf << 12);
            words[2] &= ~(0xf << 8);
            words[2] &= ~(0x7 << 5);
            evolved = 0;
            break;
        }
    }

    if (prev_form == next_form)
        evolved = 0;
    if (evolved && next_form != 33) {
        mag->bytes[3] = FC_AS_U8(next_form);
        if (FC_MagGetStage(next_form) == 4)
            words[2] &= 0x7fffffff;
    }
    return evolved;
}
