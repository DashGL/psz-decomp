// FUN_02084b94 @ 0x02084b94 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-arm9-2026-11-07-batch18.json; original draft retained for referenced provenance.
// FUN_02084b94 @ 0x02084b94 (inventory code 0x10, thumb)
// check: 2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Install cleanup table, run helper, optionally free receiver; return original receiver.
 * Field roles remain provisional. Evidence: extracted/arm9/arm9.bin
 * at named address, disassembly in scratch/coverage-high-game/02084b94.txt.
 */
extern unsigned char DAT_020fa96c[];
extern void FUN_02084bc4(void *), FUN_020ba8ac(void *);
void *FUN_02084b94(void **self) { self[0]=(void *)((unsigned int)DAT_020fa96c); FUN_02084bc4(self);  return self; }
