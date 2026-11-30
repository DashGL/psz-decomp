// FUN_0207315c @ 0x0207315c (0x3c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch06-manifest.json; original draft retained for referenced provenance.
// FUN_0207315c @ 0x0207315c (inventory code 0x36, thumb)
// check: 2.0/sp2p3 target=0x3c candidate=0x3c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-04.
 * Dispatch active mode query with nullable managers.
 * Field roles remain provisional. Evidence: extracted/arm9/arm9.bin
 * at named address, disassembly in scratch/coverage-high-game/0207315c.txt.
 */
extern char DAT_0211a210[];
extern int FUN_02074d08(void *),FUN_02073fb0(void *); int FUN_0207315c(void) { char *g=DAT_0211a210; switch(((signed char *)g)[4]) { case 1:return 1; case 2:if(*(void **)(g+36)) return FUN_02074d08(*(void **)(g+36)); break; case 3:if(*(void **)(g+40)) return FUN_02073fb0(*(void **)(g+40)); break; } return 0; }
