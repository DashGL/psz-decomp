// FUN_02061b20 - readable. matched: src/arm9/FUN_02061b20.c
/* Validate and extract multiboot segment load parameters (ARM9, ARM7, or ROM header) from a ROM header. */
#include "psz_arm_tail_v1.h"

void MBi_ReadSegmentEntry(At1MbSegRomHdr *rom_hdr, int *seg_type, At1MbSegInfoOut *out_seg, u32 *arm7_buf_ptr)
{
    switch (*seg_type) {
    case 0:
        if (rom_hdr->arm9_ram_addr >= 0x02000000u && rom_hdr->arm9_ram_addr < 0x022c0000u &&
            rom_hdr->arm9_ram_addr + rom_hdr->arm9_size <= 0x022c0000u) {
            out_seg->size = rom_hdr->arm9_size;
            out_seg->ram_addr = rom_hdr->arm9_ram_addr;
            out_seg->load_addr = out_seg->ram_addr;
            out_seg->is_arm7 = 0;
            return;
        }
        OS_Terminate();
        break;
    case 1: {
        int invalid = 0;
        int relocate = 0;
        u32 end_addr = rom_hdr->arm7_ram_addr + rom_hdr->arm7_size;
        u32 start_addr = rom_hdr->arm7_ram_addr;
        u32 seg_size = rom_hdr->arm7_size;

        if (start_addr >= 0x02000000u && start_addr < 0x023fe800u) {
            if (end_addr > 0x02300000u) {
                if (end_addr < 0x023fe800u && seg_size <= 0x40000u)
                    relocate = 1;
                else
                    invalid = 1;
            }
        } else if (start_addr >= 0x037f8000u && start_addr < 0x0380f000u) {
            if (end_addr <= 0x0380f000u)
                relocate = 1;
            else
                invalid = 1;
        } else
            invalid = 1;
        if (invalid == 1)
            OS_Terminate();
        out_seg->size = rom_hdr->arm7_size;
        out_seg->ram_addr = rom_hdr->arm7_ram_addr;
        if (!relocate)
            out_seg->load_addr = out_seg->ram_addr;
        else {
            out_seg->load_addr = *arm7_buf_ptr;
            *arm7_buf_ptr += out_seg->size;
        }
        out_seg->is_arm7 = 1;
        break;
    }
    case 2:
        out_seg->size = CARD_ROM_HEADER_COPY_SIZE;
        out_seg->ram_addr = 0x027ffe00u;
        out_seg->load_addr = 0x027ffe00u;
        out_seg->is_arm7 = 0;
        break;
    }
}
