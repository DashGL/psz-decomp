// FUN_02030ae4 - readable. matched: src/arm9/FUN_02030ae4.c
/* Initialize an empty network mesh list with null entry pointer and zero count. */
#include <psz_stage_col.h>

NetMeshList *NetMeshList_Ctor(NetMeshList *mesh_list)
{
    mesh_list->entries = 0;
    mesh_list->count = 0;
    return mesh_list;
}
