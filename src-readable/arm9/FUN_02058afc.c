// FUN_02058afc - readable. matched: src/arm9/FUN_02058afc.c
/* Walk a NitroSDK filesystem path component-by-component to resolve a target file ID or directory position. */
#include "psz_arm9_final_b.h"

int FS_SeekDirPath(FbFsFile *request)
{
    const u8 *path = request->arg.findpath.path;
    int want_dir = request->arg.findpath.find_directory;
    FbFsDirEntry entry;

    FbFs_SendCommand(request, 2);
    while (*path != '\0') {
        int seg_len = 0;
        int expect_dir;

        while (fb_is_not_path_sep(expect_dir = path[seg_len]))
            seg_len++;
        if (expect_dir || want_dir)
            expect_dir = 1;
        if (!seg_len)
            return 1;

        do {
            if (*path == '.') {
                if (seg_len == 1) {
                    path += 1;
                    break;
                }
                if ((seg_len == 2) & (path[1] == '.')) {
                    if (request->prop.dir.pos.own_id)
                        FbFs_SeekDirById(request, request->prop.dir.parent);
                    path += 2;
                    break;
                }
            }
            if (seg_len > 127)
                return 1;
            request->arg.readdirentry.p_entry = &entry;
            request->arg.readdirentry.skip_string = 0;
            for (;;) {
                if (FbFs_SendCommand(request, 3))
                    return 1;
                if (FB_U32(expect_dir) == entry.is_directory &&
                    seg_len == FB_INT(entry.name_len) &&
                    !FbFs_CompareName(path, entry.name, FB_U32(seg_len)))
                    break;
            }
            if (expect_dir) {
                request->arg.findpath.pos = entry.dir_id;
                path += seg_len;
                FbFs_SendCommand(request, 2);
            } else {
                if (want_dir)
                    return 1;
                *request->arg.findpath.result.file = entry.file_id;
                return 0;
            }
        } while (0);
        path += (*path != '\0');
    }

    if (!want_dir)
        return 1;
    *request->arg.findpath.result.dir = request->prop.dir.pos;
    return 0;
}
