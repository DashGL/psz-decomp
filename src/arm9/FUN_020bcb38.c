// FUN_020bcb38 @ 0x020bcb38 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-arm9-2026-11-07-batch12.json; original draft retained for referenced provenance.
// FUN_020bcb38 @ 0x020bcb38 (inventory code 0x24, thumb)
// check: 2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Release buffer and delete object after table reset.
 * Field roles remain provisional. Evidence: extracted/arm9/arm9.bin
 * at named address, disassembly in scratch/coverage-high-game/020bcb38.txt.
 */
extern unsigned char DAT_020fc9a0[];
extern void FUN_020ba8b4(void *),FUN_020ba8ac(void *); void *FUN_020bcb38(unsigned int *self) { self[0]=((unsigned int)DAT_020fc9a0); self[1]=0; if(self[2]) { FUN_020ba8b4((void *)self[2]); self[2]=0; } FUN_020ba8ac(self); return self; }
