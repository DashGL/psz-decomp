// FUN_020798d4 - readable. matched: src/arm9/FUN_020798d4.c
/* Format a quest resource file path from the numeric resource ID's digit prefix and category. */
#include <psz_gameplay_v5.h>

void QuestResLoader_FormatPath(QuestResLoader *loader, char *out_path)
{
    QuestResDirTable2 prefix_dirs = g_QuestResDirTable.prefix_dirs;
    QuestResDirTable4 sub_dirs = g_QuestResSubdirTable;
    char id_str[QUEST_RES_ID_STR_SIZE];
    s32 prefix_idx;
    s32 sub_idx;

    crt_snprintf(id_str, QUEST_RES_ID_STR_SIZE, g_QuestResIdFmt, loader->res_id);
    prefix_idx = (id_str[1] != '0');
    if (id_str[2] == '0')
        sub_idx = 0;
    else if (id_str[2] == '1')
        sub_idx = 1;
    else if (id_str[2] == '2')
        sub_idx = 2;
    else
        sub_idx = 3;
    crt_snprintf(out_path, QUEST_RES_PATH_BUF_SIZE, g_QuestResPathFmt,
                 prefix_dirs.dirs[prefix_idx], sub_dirs.dirs[sub_idx], id_str);
}
