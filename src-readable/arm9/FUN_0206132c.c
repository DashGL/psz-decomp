// FUN_0206132c - readable. matched: src/arm9/FUN_0206132c.c
/* Read a MultiBoot ROM header and ARM9/ARM7 segments into a cache buffer, patching clone-boot relocations if needed. */
#include "psz_arm9_final_b.h"

int MB_ReadSegment(FbMbFsFile *file, void *buf, u32 len)
{
    int loaded_ok = 0;

    if (len >= 0x164) {
        u32 rest = len;
        u8 *dst = FB_U8_PTR(buf);
        int is_own = 0;
        FbMbSegInfo *seg = 0;
        u32 *tbl = 0;
        u32 base_pos, rom_size;
        FbMbFsFile tmp_file;
        FbMbRomHeader *hdr = FB_AS_MB_ROM_HDR(buf);

        dst += 0x160;
        rest -= 0x160;

        if (file) {
            base_pos = file->pos - file->top;
            if (FbFs_ReadFile(file, buf, 0x160) < 0x160)
                rest = 0;
            rom_size = hdr->rom_size;
            if (!rom_size)
                rom_size = 0x01000000;
        } else {
            const FbMbRomHeader *own = FB_MB_OWN_ROM_HDR();

            rom_size = own->rom_size;
            if (!rom_size)
                rom_size = 0x01000000;
            is_own = 1;
            FbFs_InitFile(&tmp_file);
            FbFs_OpenFileDirect(&tmp_file, FbFs_FindArchive(g_FbMbRomArcName, 3), 0, rom_size + FB_MB_CERT_SIZE, 0xffffffffu);
            file = &tmp_file;
            base_pos = tmp_file.pos - tmp_file.top;
            FbMi_CpuCopy8(own, buf, 0x160);
            hdr->flags_60 |= 0x00406000u;
        }

        if (rest < 0x88)
            rest = 0;
        else {
            FbFs_SeekFile(file, base_pos + rom_size, 0);
            FbFs_ReadFile(file, dst, 0x88);
            dst += 0x88;
            rest -= 0x88;
        }

        if (rest >= 0x70) {
            int name_len;
            const s8 *arc_name;

            seg = FB_AS_MB_SEG_INFO(dst);
            FbMb_InitCache(dst);
            dst += 0x70;
            rest -= 0x70;
            FbMb_RegisterCacheRange(seg, 0, 0x160, buf, 3);
            arc_name = file->arc_name;
            name_len = 0;
            while (name_len < 3 && arc_name[name_len])
                name_len++;
            FbMi_CpuCopy8(arc_name, seg->name, FB_U32(name_len));
            seg->name_len = name_len;
            seg->arc = arc_name;
        } else
            rest = 0;

        if (rest < 0x10)
            rest = 0;
        else {
            tbl = FB_U32_PTR(dst);
            tbl[0] = 0;
            tbl[1] = hdr->main_rom_offset + (base_pos + file->top);
            tbl[2] = hdr->sub_rom_offset + (base_pos + file->top);
            dst += 0x10;
            rest -= 0x10;
        }

        if (rest >= hdr->main_size + hdr->sub_size) {
            u32 main_sz;
            u32 top = file->top;

            FbFs_SeekFile(file, tbl[1] - top, 0);
            FbFs_ReadFile(file, dst, hdr->main_size);
            FbMb_RegisterCacheRange(seg, tbl[1], hdr->main_size, dst, 3);
            main_sz = hdr->main_size;
            FbFs_SeekFile(file, tbl[2] - top, 0);
            FbFs_ReadFile(file, dst + main_sz, hdr->sub_size);
            FbMb_RegisterCacheRange(seg, tbl[2], hdr->sub_size, dst + main_sz, 3);
            loaded_ok = 1;
        } else if (rest >= 0xcc00) {
            u32 off;
            u32 top = file->top;

            off = tbl[1];

            FbFs_SeekFile(file, off - top, 0);
            FbFs_ReadFile(file, dst, FB_MB_CACHE_PAGE_SIZE);
            FbMb_RegisterCacheRange(seg, off, FB_MB_CACHE_PAGE_SIZE, dst, 3);

            FbFs_SeekFile(file, (off + FB_MB_CACHE_PAGE_SIZE) - top, 0);
            FbFs_ReadFile(file, dst + FB_MB_CACHE_PAGE_SIZE, FB_MB_CACHE_PAGE_SIZE);
            FbMb_RegisterCacheRange(seg, off + FB_MB_CACHE_PAGE_SIZE, FB_MB_CACHE_PAGE_SIZE, dst + FB_MB_CACHE_PAGE_SIZE, 2);

            FbFs_SeekFile(file, (off + FB_MB_CACHE_PAGE2_SIZE) - top, 0);
            FbFs_ReadFile(file, dst + FB_MB_CACHE_PAGE2_SIZE, FB_MB_CACHE_PAGE_SIZE);
            FbMb_RegisterCacheRange(seg, off + FB_MB_CACHE_PAGE2_SIZE, FB_MB_CACHE_PAGE_SIZE, dst + FB_MB_CACHE_PAGE2_SIZE, 2);

            loaded_ok = 1;
        }

        FbFs_SeekFile(file, base_pos, 0);
        if (is_own) {
            FbFs_CloseFile(&tmp_file);
            if (loaded_ok) {
                FbMbRelocInfo reloc_info;
                const u32 *patch = g_FbMbRelocPatchTable;

                reloc_info.base = hdr->main_rom_offset;
                reloc_info.dst = FB_INT(hdr->main_ram_address - hdr->main_rom_offset);
                reloc_info.src = FB_INT(seg->buf_48 - hdr->main_rom_offset);
                reloc_info.size = len;
                FbMb_PatchRelocRange(&reloc_info, 0x4000, 0x8000, 1);
                while (patch[1]) {
                    FbMb_PatchRelocRange(&reloc_info, patch[0], patch[0] + patch[1], 0);
                    patch += 2;
                }
                {
                    u8 *stub_dst = FB_U8_PTR(seg->buf_48);

                    stub_dst += FB_U32(g_FbMbArm9StubAddr) - hdr->main_ram_address;
                    *FB_U32_PTR(stub_dst) = 0xe12fff1eu;
                }
            }
        }
        if (loaded_ok)
            FbDC_FlushRangeAlt(buf, len);
    }
    return loaded_ok;
}
