// FUN_0204276c @ 0x0204276c (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch12-manifest.json; original draft retained for referenced provenance.
// FUN_0204276c @ 0x0204276c (inventory code 0x20, thumb)
// check: 2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM disassembly reconstruction, 2026-11-04, low-game batch 13.
 * Object identities are provisional. Evidence: scratch/coverage-low-game-b13/0204276c.txt.
 */
extern void * DAT_02108d68;
extern void FUN_02050e30(void); extern void FUN_0203f894(void); extern void FUN_020ba8ac(void *);
void FUN_0204276c(void) { void *p; FUN_02050e30(); FUN_0203f894(); p=DAT_02108d68; if(p) { if(p) FUN_020ba8ac(p); DAT_02108d68=0; } }
