// FUN_0200593c - readable. matched: src/arm9/FUN_0200593c.c
/* Compute IEEE-754 double-precision power x^y via fdlibm range reduction, polynomial approximation, and errno handling. */
#define FA_SELF_0200593C
#include "psz_arm9_final_a.h"

double FaMath_Pow(double base, double exponent)
{
    double res_z, abs_x, z_hi, z_lo, prod_hi, prod_lo;
    double y_hi, term1, term2, poly_r, sign_s, tmp_t, term_u, term_v, term_w;
    int idx_i, idx_j, exp_k, exp_is_int, exp_n, sign_neg;
    int hi_x, hi_y, abs_hi_x, abs_hi_y;
    unsigned lo_x, lo_y;

    hi_x = FA_DBL_HI(base);
    lo_x = FA_DBL_LO(base);
    hi_y = FA_DBL_HI(exponent);
    lo_y = FA_DBL_LO(exponent);
    abs_hi_x = hi_x & 0x7fffffff;
    abs_hi_y = hi_y & 0x7fffffff;

    if (!(abs_hi_y | lo_y))
        return fa_pow_one;

    if (abs_hi_x > 0x7ff00000 || (abs_hi_x == 0x7ff00000 && FA_NEZ(lo_x))
        || abs_hi_y > 0x7ff00000 || (abs_hi_y == 0x7ff00000 && FA_NEZ(lo_y)))
        return base + exponent;

    exp_is_int = 0;
    if (hi_x < 0) {
        if (abs_hi_y >= 0x43400000)
            exp_is_int = 2;
        else if (abs_hi_y >= 0x3ff00000) {
            exp_k = (abs_hi_y >> 20) - 0x3ff;
            if (exp_k > 20) {
                idx_j = lo_y >> (52 - exp_k);
                if ((FA_UINT(idx_j) << (52 - exp_k)) == lo_y)
                    exp_is_int = 2 - (idx_j & 1);
            } else if (!lo_y) {
                idx_j = abs_hi_y >> (20 - exp_k);
                if ((idx_j << (20 - exp_k)) == abs_hi_y)
                    exp_is_int = 2 - (idx_j & 1);
            }
        }
    }

    if (!lo_y) {
        if (abs_hi_y == 0x7ff00000) {
            if (!((abs_hi_x - 0x3ff00000) | lo_x))
                return exponent - exponent;
            else if (abs_hi_x >= 0x3ff00000)
                return (hi_y >= 0) ? exponent : fa_pow_zero;
            else
                return (hi_y < 0) ? -exponent : fa_pow_zero;
        }
        if (abs_hi_y == 0x3ff00000) {
            if (hi_y < 0)
                return fa_pow_one / base;
            return base;
        }
        if (hi_y == 0x40000000)
            return base * base;
        if (hi_y == 0x3fe00000) {
            if (hi_x >= 0)
                return FaMath_Sqrt(base);
        }
    }

    abs_x = FaMath_Fabs(base);

    if (!lo_x) {
        if (abs_hi_x == 0x7ff00000 || !abs_hi_x || abs_hi_x == 0x3ff00000) {
            res_z = abs_x;
            if (hi_y < 0)
                res_z = fa_pow_one / res_z;
            if (hi_x < 0) {
                if (!((abs_hi_x - 0x3ff00000) | exp_is_int))
                    res_z = (res_z - res_z) / (res_z - res_z);
                else if (exp_is_int == 1)
                    res_z = -res_z;
            }
            return res_z;
        }
    }

    sign_neg = (hi_x >> 31) + 1;

    if (!(sign_neg | exp_is_int)) {
        g_FaErrno = 33;
        return FA_DOUBLE(g_FaFloatNanDomain);
    }

    if (abs_hi_y > 0x41e00000) {
        if (abs_hi_y > 0x43f00000) {
            if (abs_hi_x <= 0x3fefffff)
                return (hi_y < 0) ? fa_pow_huge * fa_pow_huge : fa_pow_tiny * fa_pow_tiny;
            if (abs_hi_x >= 0x3ff00000)
                return (hi_y > 0) ? fa_pow_huge * fa_pow_huge : fa_pow_tiny * fa_pow_tiny;
        }

        if (abs_hi_x < 0x3fefffff)
            return (hi_y < 0) ? fa_pow_huge * fa_pow_huge : fa_pow_tiny * fa_pow_tiny;
        if (abs_hi_x > 0x3ff00000)
            return (hi_y > 0) ? fa_pow_huge * fa_pow_huge : fa_pow_tiny * fa_pow_tiny;

        tmp_t = base - fa_pow_one;
        term_w = (tmp_t * tmp_t) * (0.5 - tmp_t * (0.3333333333333333333333 - tmp_t * 0.25));
        term_u = fa_pow_ivln2_h * tmp_t;
        term_v = tmp_t * fa_pow_ivln2_l - term_w * fa_pow_ivln2;
        term1 = term_u + term_v;
        FA_DBL_LO(term1) = 0;
        term2 = term_v - (term1 - term_u);
    } else {
        double s_sq, s_hi, s_lo, t_hi, t_lo;
        exp_n = 0;

        if (abs_hi_x < 0x00100000) {
            abs_x *= fa_pow_two53;
            exp_n -= 53;
            abs_hi_x = FA_DBL_HI(abs_x);
        }
        exp_n += (abs_hi_x >> 20) - 0x3ff;
        idx_j = abs_hi_x & 0x000fffff;

        abs_hi_x = idx_j | 0x3ff00000;
        if (idx_j <= 0x3988E)
            exp_k = 0;
        else if (idx_j < 0xBB67A)
            exp_k = 1;
        else {
            exp_k = 0;
            exp_n += 1;
            abs_hi_x -= 0x00100000;
        }
        FA_DBL_HI(abs_x) = abs_hi_x;

        term_u = abs_x - g_FaPowBp[exp_k];
        term_v = fa_pow_one / (abs_x + g_FaPowBp[exp_k]);
        sign_s = term_u * term_v;
        s_hi = sign_s;
        FA_DBL_LO(s_hi) = 0;

        t_hi = fa_pow_zero;
        FA_DBL_HI(t_hi) = ((abs_hi_x >> 1) | 0x20000000) + FA_POW_HALF_MANT_BIAS + (exp_k << 18);
        t_lo = abs_x - (t_hi - g_FaPowBp[exp_k]);
        s_lo = term_v * ((term_u - s_hi * t_hi) - s_hi * t_lo);

        s_sq = sign_s * sign_s;
        poly_r = s_sq * s_sq * (fa_pow_L1 + s_sq * (fa_pow_L2 + s_sq * (fa_pow_L3 + s_sq * (fa_pow_L4 + s_sq * (fa_pow_L5 + s_sq * fa_pow_L6)))));
        poly_r += s_lo * (s_hi + sign_s);
        s_sq = s_hi * s_hi;
        t_hi = 3.0 + s_sq + poly_r;
        FA_DBL_LO(t_hi) = 0;
        t_lo = poly_r - ((t_hi - 3.0) - s_sq);

        term_u = s_hi * t_hi;
        term_v = s_lo * t_hi + t_lo * sign_s;

        prod_hi = term_u + term_v;
        FA_DBL_LO(prod_hi) = 0;
        prod_lo = term_v - (prod_hi - term_u);
        z_hi = fa_pow_cp_h * prod_hi;
        z_lo = fa_pow_cp_l * prod_hi + prod_lo * fa_pow_cp + g_FaPowDpLow[exp_k];

        tmp_t = FA_DOUBLE(exp_n);
        term1 = ((z_hi + z_lo) + g_FaPowDpHigh[exp_k]) + tmp_t;
        FA_DBL_LO(term1) = 0;
        term2 = z_lo - (((term1 - tmp_t) - g_FaPowDpHigh[exp_k]) - z_hi);
    }

    sign_s = fa_pow_one;
    if (!(sign_neg | (exp_is_int - 1)))
        sign_s = -fa_pow_one;

    y_hi = exponent;
    FA_DBL_LO(y_hi) = 0;
    prod_lo = (exponent - y_hi) * term1 + exponent * term2;
    prod_hi = y_hi * term1;
    res_z = prod_lo + prod_hi;
    idx_j = FA_DBL_HI(res_z);
    idx_i = FA_DBL_LO(res_z);
    if (idx_j >= 0x40900000) {
        if (FA_NEZ((idx_j - 0x40900000) | idx_i))
            return sign_s * fa_pow_huge * fa_pow_huge;
        if (prod_lo + fa_pow_ovt > res_z - prod_hi)
            return sign_s * fa_pow_huge * fa_pow_huge;
    } else if ((idx_j & 0x7fffffff) >= 0x4090cc00) {
        if (FA_NEZ((idx_j - 0xc090cc00) | idx_i))
            return sign_s * fa_pow_tiny * fa_pow_tiny;
        if (prod_lo <= res_z - prod_hi)
            return sign_s * fa_pow_tiny * fa_pow_tiny;
    }

    idx_i = idx_j & 0x7fffffff;
    exp_k = (idx_i >> 20) - 0x3ff;
    exp_n = 0;
    if (idx_i > 0x3fe00000) {
        exp_n = idx_j + (0x00100000 >> (exp_k + 1));
        exp_k = ((exp_n & 0x7fffffff) >> 20) - 0x3ff;
        tmp_t = fa_pow_zero;
        FA_DBL_HI(tmp_t) = exp_n & ~(0x000fffff >> exp_k);
        exp_n = ((exp_n & 0x000fffff) | 0x00100000) >> (20 - exp_k);
        if (idx_j < 0)
            exp_n = -exp_n;
        prod_hi -= tmp_t;
    }
    tmp_t = prod_lo + prod_hi;
    FA_DBL_LO(tmp_t) = 0;
    term_u = tmp_t * fa_pow_lg2_h;
    term_v = (prod_lo - (tmp_t - prod_hi)) * fa_pow_lg2 + tmp_t * fa_pow_lg2_l;
    res_z = term_u + term_v;
    term_w = term_v - (res_z - term_u);
    tmp_t = res_z * res_z;
    term1 = res_z - tmp_t * (fa_pow_P1 + tmp_t * (fa_pow_P2 + tmp_t * (fa_pow_P3 + tmp_t * (fa_pow_P4 + tmp_t * fa_pow_P5))));
    poly_r = (res_z * term1) / (term1 - fa_pow_two) - (term_w + res_z * term_w);
    res_z = fa_pow_one - (poly_r - res_z);
    idx_j = FA_DBL_HI(res_z);
    idx_j = FA_UINT(idx_j) + (FA_UINT(exp_n) << 20);
    if ((idx_j >> 20) <= 0)
        res_z = FaMath_Scalbn(res_z, exp_n);
    else
        FA_DBL_HI(res_z) += FA_UINT(exp_n) << 20;
    return sign_s * res_z;
}
