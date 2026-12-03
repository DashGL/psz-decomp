// FUN_02003914 - readable. matched: src/arm9/FUN_02003914.c
/* Sort an array of fixed-size elements in place using heapsort with the caller's comparator (qsort). */
#include "psz_sdk_arm_v4.h"

void MSL_QSort(char *array_base, u32 elem_count, u32 elem_size, s32 (*cmp_fn)(const void *, const void *))
{
    u32 left_idx, sift_idx, swap_rem;
    char *child_ptr, *parent_ptr, *left_ptr, *right_ptr, *src_ptr, *dst_ptr;

    if (elem_count < 2)
        return;
    left_idx = (elem_count >> 1) + 1;
    left_ptr = array_base + elem_size * (left_idx - 1);
    right_ptr = array_base + elem_size * (elem_count - 1);
    for (;;) {
        if (left_idx > 1) {
            left_idx--;
            left_ptr -= elem_size;
        } else {
            swap_rem = elem_size;
            src_ptr = right_ptr;
            dst_ptr = left_ptr;
            while (swap_rem) {
                char byte_a = *src_ptr;
                char byte_b = *dst_ptr;
                swap_rem--;
                *dst_ptr++ = byte_a;
                *src_ptr++ = byte_b;
            }
            elem_count--;
            if (elem_count == 1)
                return;
            right_ptr -= elem_size;
        }
        sift_idx = left_idx;
        child_ptr = array_base + elem_size * (left_idx - 1);
        while ((sift_idx << 1) <= elem_count) {
            sift_idx <<= 1;
            parent_ptr = child_ptr;
            child_ptr = array_base + elem_size * (sift_idx - 1);
            if (sift_idx < elem_count && cmp_fn(child_ptr, child_ptr + elem_size) < 0) {
                sift_idx++;
                child_ptr += elem_size;
            }
            if (cmp_fn(parent_ptr, child_ptr) >= 0)
                break;
            swap_rem = elem_size;
            dst_ptr = child_ptr;
            while (swap_rem) {
                char byte_a = *parent_ptr;
                char byte_b = *dst_ptr;
                *parent_ptr++ = byte_b;
                *dst_ptr++ = byte_a;
                swap_rem--;
            }
        }
    }
}
