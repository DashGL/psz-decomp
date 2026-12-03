// FUN_02059cfc - readable. matched: src/arm9/FUN_02059cfc.c
/* Resolve a NitroFS path (optional archive prefix and leading slash) and dispatch a FINDPATH command. */
#include "psz_arm_tail_v1.h"

int FSi_FindPath(At1FsFindPathFile *req, const u8 *path, u32 file_out, u32 dir_out)
{
    At1FsDirPos base_dir;
    int prefix_len;
    char *archive;

    if (*path == '/' || *path == '\\') {
        base_dir.archive = g_FsCurrentDir.archive;
        base_dir.dir_id = 0;
        base_dir.pos = 0;
        base_dir._pad06 = 0;
        path++;
    } else {
        base_dir = g_FsCurrentDir;
        for (prefix_len = 0; prefix_len <= 3; prefix_len++) {
            if (!path[prefix_len] || path[prefix_len] == '/' || path[prefix_len] == '\\')
                break;
            if (path[prefix_len] == ':') {
                archive = FS_FindArchive(AT1_CPTR(path), prefix_len);
                if (!archive)
                    return 0;
                if (!At1_FsIsArchiveLoadedRaw(archive))
                    return 0;
                base_dir.archive = archive;
                base_dir.pos = 0;
                base_dir._pad06 = 0;
                base_dir.dir_id = 0;
                path += prefix_len + 1;
                if (*path == '/' || *path == '\\')
                    path++;
                break;
            }
        }
    }
    req->archive = base_dir.archive;
    req->path = path;
    req->base_dir = base_dir;
    if (dir_out) {
        req->find_directory = 1;
        req->result_ptr = dir_out;
    } else {
        req->find_directory = 0;
        req->result_ptr = file_out;
    }
    return FSi_SendCommand(req, FS_COMMAND_FINDPATH);
}
