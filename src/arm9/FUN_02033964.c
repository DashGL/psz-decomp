// FUN_02033964 @ 0x02033964 (0x20, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch18-manifest.json; original draft retained for referenced provenance.
// FUN_02033964 @ 0x02033964 (inventory code 0x1c, thumb)
// check: 2.0/sp2p3 target=0x20 candidate=0x20 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM disassembly reconstruction, 2026-11-04, low-game batch 9.
 * Install dispatch table, run two cleanups and free storage; target returns original address.
 * Object identities are provisional. Evidence: scratch/coverage-low-game-b9/02033964.txt.
 */
extern unsigned char DAT_020f6d28[];
extern void FUN_02033b58(void *),FUN_020338a8(void *),FUN_020ba8ac(void *);
void *FUN_02033964(unsigned int *self) { self[0]=((unsigned int)DAT_020f6d28); FUN_02033b58(self); FUN_020338a8(self); FUN_020ba8ac(self); return self; }
