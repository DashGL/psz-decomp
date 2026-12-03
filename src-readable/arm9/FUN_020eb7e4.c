// FUN_020eb7e4 - readable. matched: src/arm9/FUN_020eb7e4.c
/* Static initializer: construct the static catalog dialog and register its destructor. */
#include "psz_upper_v4.h"

void *StaticInit_CatalogDialogAtExit(void)
{
    Upper4_CatalogDialog_Ctor(g_StaticCatalogDialogObj);
    return Upper4_RegisterAtExit(g_StaticCatalogDialogObj, Upper4_CatalogDialog_Dtor, g_StaticCatalogAtExitNode);
}
