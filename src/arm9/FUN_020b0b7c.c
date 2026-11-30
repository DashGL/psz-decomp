// FUN_020b0b7c @ 0x020b0b7c (0x20, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-arm9-2026-11-07-batch15.json; original draft retained for referenced provenance.
// FUN_020b0b7c @ 0x020b0b7c (inventory code 0x1c, thumb)
// check: 2.0/sp2p3 target=0x20 candidate=0x20 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Release optional child through optional global manager and clear child.
 * Field roles remain provisional. Evidence: extracted/arm9/arm9.bin
 * at named address, disassembly in scratch/coverage-high-game/020b0b7c.txt.
 */
extern void * DAT_02108c84;
extern void FUN_02033db0(void *,void *); void FUN_020b0b7c(void **self) { void *manager=DAT_02108c84; if(manager && self[8]) { FUN_02033db0(manager,self[8]); self[8]=0; } }
