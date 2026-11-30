// FUN_020734f4 @ 0x020734f4 (0x8, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch04-manifest.json; original draft retained for referenced provenance.
// FUN_020734f4 @ 0x020734f4 (inventory code 0x4, thumb)
// check: 2.0/sp2p3 target=0x8 candidate=0x8 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Return address of global record array.
 * Field roles remain provisional. Evidence: extracted/arm9/arm9.bin
 * at named address, disassembly in scratch/coverage-high-game/020734f4.txt.
 */
extern unsigned char DAT_0211a250[];
void *FUN_020734f4(void) { return (void *)((unsigned int)DAT_0211a250); }
