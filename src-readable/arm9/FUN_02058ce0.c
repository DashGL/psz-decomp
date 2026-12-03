// FUN_02058ce0 - readable. matched: src/arm9/FUN_02058ce0.c
/* Reconstruct the full archive-prefixed path string for an open NitroSDK file or directory handle. */
#include "psz_arm9_final_b.h"

int FS_GetPathNameCore(FbFsFile *file)
{
    FbFsArchive *arc = file->arc;
    FbFsDirEntry entry;
    FbFsFile iter_file;
    u32 total, file_id, dir_pos, dir_count, dir_id;
    u8 *dst;

    FbFs_InitFile(&iter_file);
    iter_file.arc = file->arc;

    if (fb_fs_is_dir(file)) {
        dir_id = file->prop.dir.pos.own_id;
        file_id = 0x10000;
    } else {
        file_id = file->prop.file.own_id;
        if (file->arg.getpath.total_len)
            dir_id = file->arg.getpath.dir_id;
        else {
            dir_pos = 0;
            dir_count = 0;
            dir_id = 0x10000;
            do {
                FbFs_SeekDirById(&iter_file, dir_pos);
                if (!dir_pos)
                    dir_count = iter_file.prop.dir.parent;
                iter_file.arg.readdirentry.p_entry = &entry;
                iter_file.arg.readdirentry.skip_string = 1;
                while (!FbFs_SendCommand(&iter_file, 3)) {
                    if (!entry.is_directory && entry.file_id.file_id == file_id) {
                        dir_id = iter_file.prop.dir.pos.own_id;
                        break;
                    }
                }
            } while (dir_id == 0x10000 && ++dir_pos < dir_count);
        }
    }

    if (dir_id == 0x10000) {
        file->arg.getpath.total_len = 0;
        return 1;
    }

    if (!file->arg.getpath.total_len) {
        u32 cur_dir;
        u32 path_len = 0;

        if (arc->pack <= 0xff)
            path_len += 1;
        else if (arc->pack <= 0xff00)
            path_len += 2;
        else
            path_len += 3;
        path_len += 2;
        if (file_id != 0x10000)
            path_len += entry.name_len;
        cur_dir = dir_id;
        if (cur_dir) {
            FbFs_SeekDirById(&iter_file, cur_dir);
            do {
                FbFs_SeekDirById(&iter_file, iter_file.prop.dir.parent);
                iter_file.arg.readdirentry.p_entry = &entry;
                iter_file.arg.readdirentry.skip_string = 1;
                while (!FbFs_SendCommand(&iter_file, 3)) {
                    if (entry.is_directory && entry.dir_id.own_id == cur_dir) {
                        path_len += entry.name_len + 1;
                        break;
                    }
                }
                cur_dir = iter_file.prop.dir.pos.own_id;
            } while (cur_dir);
        }
        file->arg.getpath.total_len = FB_U16(path_len + 1);
        file->arg.getpath.dir_id = FB_U16(dir_id);
    }

    {
        dst = file->arg.getpath.buf;
        if (!dst)
            return 0;
        total = file->arg.getpath.total_len;
        if (file->arg.getpath.buf_len < total)
            return 1;
        {
            u32 ofs = 0;
            u32 name_len = fb_fs_archive_name_len(arc);

            FbMi_CpuCopy8(arc, dst + ofs, name_len);
            ofs += name_len;
            FbMi_CpuCopy8(g_FbFsColonSlash, dst + ofs, 2);
        }
        FbFs_SeekDirById(&iter_file, dir_id);
        if (file_id != 0x10000) {
            iter_file.arg.readdirentry.p_entry = &entry;
            iter_file.arg.readdirentry.skip_string = 0;
            while (!FbFs_SendCommand(&iter_file, 3)) {
                if (!entry.is_directory && entry.file_id.file_id == file_id)
                    break;
            }
            {
                u32 copy_len = entry.name_len + 1;

                FbMi_CpuCopy8(entry.name, dst + total - copy_len, copy_len);
                total -= copy_len;
            }
        } else {
            *(dst + total - 1) = 0;
            total -= 1;
        }
        if (dir_id) {
            do {
                FbFs_SeekDirById(&iter_file, iter_file.prop.dir.parent);
                iter_file.arg.readdirentry.p_entry = &entry;
                iter_file.arg.readdirentry.skip_string = 0;
                dst[total - 1] = '/';
                total -= 1;
                while (!FbFs_SendCommand(&iter_file, 3)) {
                    if (entry.is_directory && entry.dir_id.own_id == dir_id) {
                        u32 copy_len = entry.name_len;

                        FbMi_CpuCopy8(entry.name, dst + total - copy_len, copy_len);
                        total -= copy_len;
                        break;
                    }
                }
                dir_id = iter_file.prop.dir.pos.own_id;
            } while (dir_id);
        }
    }
    return 0;
}
