// FUN_020d1ee8 - readable. matched: src/arm9/FUN_020d1ee8.c
/* Replace backslashes with forward slashes in a GPI transfer path string in place. */
#include "psz_upper_v3.h"

s8 *Gpi_NormalizePathSlashes(s8 *path)
{
    s8 *origin = path;
    while (*path) {
        if (*path == '\\')
            *path = '/';
        path++;
    }
    return origin;
}
