// FUN_0200169c - readable. matched: src/arm9/FUN_0200169c.c
/* Parse a single printf conversion specification (flags, width, precision, length, specifier) into FaPrintFormat. */
#include "psz_arm9_final_a.h"

const signed char *FaMsl_ParsePrintfFormat(const signed char *fmt_str, char **var_args, FaPrintFormat *out_fmt)
{
    FaPrintFormat spec;
    const signed char *cursor = fmt_str + 1;
    int ch = *cursor;
    int keep_reading;

    spec.justification_options = 1;
    spec.sign_options = 0;
    spec.precision_specified = 0;
    spec.alternate_form = 0;
    spec.argument_options = 0;
    spec.field_width = 0;
    spec.precision = 0;

    if (ch == '%') {
        spec.conversion_char = ch;
        *out_fmt = spec;
        return cursor + 1;
    }

    for (;;) {
        keep_reading = 1;
        switch (ch) {
        case '-':
            spec.justification_options = 0;
            break;
        case '+':
            spec.sign_options = 1;
            break;
        case ' ':
            if (spec.sign_options != 1)
                spec.sign_options = 2;
            break;
        case '#':
            spec.alternate_form = 1;
            break;
        case '0':
            if (spec.justification_options)
                spec.justification_options = 2;
            break;
        default:
            keep_reading = 0;
            break;
        }
        if (keep_reading)
            ch = *++cursor;
        else
            break;
    }

    if (ch == '*') {
        spec.field_width = FA_VA_ARG_INT(var_args);
        if (spec.field_width < 0) {
            spec.justification_options = 0;
            spec.field_width = -spec.field_width;
        }
        ch = *++cursor;
    } else {
        while (FaCtype_IsDigit(ch)) {
            spec.field_width = spec.field_width * 10 + (ch - '0');
            ch = *++cursor;
        }
    }

    if (spec.field_width > 509) {
        spec.conversion_char = 255;
        *out_fmt = spec;
        return cursor + 1;
    }

    if (ch == '.') {
        ch = *++cursor;
        spec.precision_specified = 1;
        if (ch == '*') {
            spec.precision = FA_VA_ARG_INT(var_args);
            ch = *++cursor;
            if (spec.precision < 0)
                spec.precision_specified = 0;
        } else {
            while (FaCtype_IsDigit(ch)) {
                spec.precision = spec.precision * 10 + (ch - '0');
                ch = *++cursor;
            }
        }
    }

    keep_reading = 1;
    switch (ch) {
    case 'h':
        spec.argument_options = 2;
        if (cursor[1] == 'h') {
            spec.argument_options = 1;
            ch = *++cursor;
        }
        break;
    case 'l':
        spec.argument_options = 3;
        if (cursor[1] == 'l') {
            spec.argument_options = 4;
            ch = *++cursor;
        }
        break;
    case 'L':
        spec.argument_options = 9;
        break;
    case 'j':
        spec.argument_options = 6;
        break;
    case 't':
        spec.argument_options = 8;
        break;
    case 'z':
        spec.argument_options = 7;
        break;
    default:
        keep_reading = 0;
        break;
    }
    if (keep_reading)
        ch = *++cursor;

    spec.conversion_char = ch;
    switch (ch) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (spec.argument_options == 9)
            spec.conversion_char = 255;
        else if (!spec.precision_specified)
            spec.precision = 1;
        else if (spec.justification_options == 2)
            spec.justification_options = 1;
        break;
    case 'f':
    case 'F':
        if (spec.argument_options == 2 || spec.argument_options == 6 || spec.argument_options == 7
            || spec.argument_options == 8 || spec.argument_options == 4)
            spec.conversion_char = 255;
        else if (!spec.precision_specified)
            spec.precision = 6;
        break;
    case 'a':
    case 'A':
        if (!spec.precision_specified)
            spec.precision = 13;
        if (spec.argument_options == 2 || spec.argument_options == 6 || spec.argument_options == 7
            || spec.argument_options == 8 || spec.argument_options == 4 || spec.argument_options == 1)
            spec.conversion_char = 255;
        break;
    case 'g':
    case 'G':
        if (!spec.precision)
            spec.precision = 1;
    case 'e':
    case 'E':
        if (spec.argument_options == 2 || spec.argument_options == 6 || spec.argument_options == 7
            || spec.argument_options == 8 || spec.argument_options == 4 || spec.argument_options == 1)
            spec.conversion_char = 255;
        else if (!spec.precision_specified)
            spec.precision = 6;
        break;
    case 'p':
        spec.conversion_char = 'x';
        spec.alternate_form = 1;
        spec.argument_options = 3;
        spec.precision = 8;
        break;
    case 'c':
        if (spec.argument_options == 3)
            spec.argument_options = 5;
        else if (spec.precision_specified || spec.argument_options)
            spec.conversion_char = 255;
        break;
    case 's':
        if (spec.argument_options == 3)
            spec.argument_options = 5;
        else if (spec.argument_options)
            spec.conversion_char = 255;
        break;
    case 'n':
        if (spec.argument_options == 9)
            spec.conversion_char = 255;
        break;
    default:
        spec.conversion_char = 255;
        break;
    }

    *out_fmt = spec;
    return cursor + 1;
}
