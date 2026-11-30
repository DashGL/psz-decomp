// FUN_0209e000 @ 0x0209e000 (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-arm9-2026-11-07-batch16.json; original draft retained for referenced provenance.
// FUN_0209e000 @ 0x0209e000 (inventory code 0x18, thumb)
// check: 2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Release both owned fields through helpers if global object present.
 * Field roles remain provisional. Evidence: extracted/arm9/arm9.bin
 * at named address, disassembly in scratch/coverage-high-game/0209e000.txt.
 */
extern void * DAT_0211a624;
extern void FUN_0209e01c(void *),FUN_0209e03c(void *); void FUN_0209e000(void) { void *p=DAT_0211a624; if(p) { FUN_0209e01c(p); FUN_0209e03c(DAT_0211a624); } }
