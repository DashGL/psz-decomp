// FUN_020c3f90 - readable. matched: src/arm9/FUN_020c3f90.c
/* Format a printf-style string (%c/%d/%f/%s/%x/%%) with width/precision padding into a bounded control-1 text buffer. */
#include "psz_arm9_final_d.h"

int FdText_FormatControl1(s8 *dst, u32 capacity, const s8 *fmt, ...)
{
    FdVaList args = FD_VA_START(fmt);
    int ch, zero_pad, align_mode, width, precision;
    int int_val, int_len, flt_len;
    s8 *term_ptr;

    if (!dst || !fmt || dst == fmt || capacity < 1)
        return 0;

    term_ptr = dst;
    while ((ch = fmt[0]) && capacity >= 1) {
        if (ch == '%') {
            int pos = 1;
            zero_pad = 0;
            align_mode = 0;
            width = 0;
            precision = 0;

            if (fmt[pos] == '-') {
                pos++;
                align_mode = 1;
            }
            if (fmt[pos] == '0') {
                pos++;
                zero_pad = 1;
            }
            if (fmt[pos] >= '0' && fmt[pos] <= '9') {
                width = fmt[pos];
                pos++;
                width -= '0';
                if (fmt[pos] >= '0' && fmt[pos] <= '9') {
                    width = width * 10 + fmt[pos];
                    width -= '0';
                    pos++;
                }
                if (align_mode == 0)
                    align_mode = 2;
            }
            if (fmt[pos] == '.') {
                precision = fmt[pos + 1];
                precision -= '0';
                if (fmt[pos + 2] >= '0' && fmt[pos + 2] <= '9') {
                    precision = precision * 10 + fmt[pos + 2];
                    precision -= '0';
                }
                pos += 3;
            }
            if (width >= 20 || (precision > 0 && width + 1 + precision >= 20)) {
                precision = 0;
                if (width >= 20)
                    width = 19;
            }

            switch (fmt[pos]) {
            case 'c':
            case 'C': {
                s8 chr = FD_AS_S8(FD_VA_ARG(args, int));
                if (chr) {
                    *dst = chr;
                    dst++;
                    capacity--;
                }
                fmt += pos + 1;
                break;
            }
            case 'd':
            case 'D':
            case 'i':
            case 'I': {
                s8 int_buf[128];
                s8 *out_cur;
                u32 copied;
                int_val = FD_VA_ARG(args, int);
                int_len = 0;
                crt_clear(FD_AS_U8_PTR(int_buf), 128);
                crt_snprintf(FD_AS_CHAR_PTR(int_buf), 128, FD_AS_CCHAR_PTR(FdText_FmtIntDat), int_val);
                out_cur = FdText_ScratchBuf;
                while (int_buf[int_len]) {
                    *out_cur = int_buf[int_len];
                    out_cur++;
                    int_len++;
                }
                *out_cur = 0;
                FdText_PadInteger(FdText_ScratchBuf, width, align_mode, 20, zero_pad ? '0' : ' ');
                copied = PSZ_StrCopyPadControl1(dst, FdText_ScratchBuf, capacity);
                dst += copied;
                capacity -= copied;
                fmt += pos + 1;
                break;
            }
            case 'e':
            case 'E':
            case 'f':
            case 'F':
            case 'g':
            case 'G': {
                s8 flt_buf[128];
                float flt_val = FD_AS_FLOAT(FD_VA_ARG(args, double));
                int scan_idx, trim_pos;
                u32 copied;
                flt_len = 0;
                crt_clear(FD_AS_U8_PTR(flt_buf), 128);
                crt_snprintf(FD_AS_CHAR_PTR(flt_buf), 128, FD_AS_CCHAR_PTR(FdText_FmtFloatDat), FD_AS_DOUBLE(flt_val));
                scan_idx = 0;
                trim_pos = -1;
                while (flt_buf[scan_idx]) {
                    if (flt_buf[scan_idx] == '0') {
                        if (trim_pos == -1)
                            trim_pos = scan_idx - 1;
                    } else
                        trim_pos = -1;
                    scan_idx++;
                }
                if (trim_pos > 0) {
                    if (trim_pos < 126)
                        trim_pos++;
                    flt_buf[trim_pos] = 0;
                }
                while (flt_buf[flt_len])
                    flt_len++;
                FdText_PadFloat(FdText_ScratchBuf, width, precision, align_mode, 20);
                copied = PSZ_StrCopyPadControl1(dst, FdText_ScratchBuf, capacity);
                dst += copied;
                capacity -= copied;
                fmt += pos + 1;
                break;
            }
            case 's':
            case 'S': {
                const s8 *str_arg = FD_VA_ARG(args, const s8 *);
                if (str_arg) {
                    u32 copied = PSZ_StrCopyPadControl1(dst, str_arg, capacity);
                    if (FD_AS_INT(copied) >= 1) {
                        dst += copied;
                        capacity -= copied;
                    }
                }
                fmt += pos + 1;
                break;
            }
            case '%':
                *dst = '%';
                dst++;
                capacity--;
                fmt += pos + 1;
                break;
            case 'x':
            case 'X': {
                u32 hex_val = FD_VA_ARG(args, u32);
                int out_idx = 0;
                int nib_idx;
                u32 copied;
                for (nib_idx = 0; nib_idx < 8; nib_idx++) {
                    int nibble;
                    FdText_ScratchBuf[out_idx] = FD_AS_S8(hex_val & (0xf0000000u >> (nib_idx * 4)));
                    nibble = FdText_ScratchBuf[out_idx];
                    if (nibble > 0 || out_idx > 1) {
                        FdText_ScratchBuf[out_idx] = FD_AS_S8((nibble >> ((7 - nib_idx) * 4)) + '0');
                        out_idx++;
                    }
                }
                FdText_ScratchBuf[out_idx] = 0;
                copied = PSZ_StrCopyPadControl1(dst, FdText_ScratchBuf, capacity);
                dst += copied;
                capacity -= copied;
                fmt += pos + 1;
                break;
            }
            case 'o':
            case 'O':
            default:
                *dst = FD_AS_S8(ch);
                capacity--;
                dst++;
                fmt++;
                break;
            }
        } else {
            *dst = FD_AS_S8(ch);
            capacity--;
            dst++;
            fmt++;
        }
    }

    if (capacity >= 1)
        term_ptr = dst;
    else if (dst - 1 > term_ptr)
        term_ptr = dst - 1;
    *term_ptr = 0;
    return 1;
}
