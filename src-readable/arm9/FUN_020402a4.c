// FUN_020402a4 - readable. matched: src/arm9/FUN_020402a4.c
/* Format the current room and floor tag into a land resource path, load it aligned, and resolve its table. */
#include <psz_stage_v4.h>

void StageLandLoader_LoadFloorTable(StageLandLoaderV4 *loader)
{
    s32 area_key[5];
    char room_name[12];
    char file_path[STAGE_PATH_BUF_LEN];
    {
        char locale_tag[4];
        s32 file_size;
        void *raw_buf;
        AreaMgr_GetAreaKeyV4(area_key, g_StageAreaMgrV4);
        AreaKey_FormatRoomNameV4(area_key, room_name);
        SceneLandManager_FormatFloorV4(locale_tag);
        crt_snprintf(file_path, STAGE_PATH_BUF_LEN, g_StageLandPathFmtV4,
                     g_StageLandPathRootV4, g_StageLandPathSubV4, locale_tag, room_name, g_StageLandPathExtV4);
        raw_buf = File_LoadAlignedV4(file_path, &file_size, STAGE_FILE_ALIGN_16);
        loader->raw_file = raw_buf;
        if (raw_buf)
            loader->rel_table = Rel_ResolveTableV4(raw_buf);
    }
}
