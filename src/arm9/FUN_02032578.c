// FUN_02032578 @ 0x02032578 (0x54, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch19-manifest.json; original draft retained for referenced provenance.
// FUN_02032578 @ 0x02032578 (inventory code 0x4e, thumb)
// check: 2.0/sp2p3 target=0x54 candidate=0x54 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM disassembly reconstruction, 2026-11-04, low-game batch 37.
 * Object identities are provisional. Evidence: scratch/coverage-low-game-b37/02032578.txt.
 */
extern char * DAT_02108c68;
extern void FUN_0207f418(void *);extern void FUN_0206d198(void *);extern void FUN_0206d0cc(void *);extern void FUN_020324b0(void *);
void FUN_02032578(char *s) {FUN_0207f418(s+12);FUN_0207f418(s+20);FUN_0207f418(s+16);FUN_0207f418(s+24);FUN_0206d198(s+36);FUN_0206d0cc(s+56);*(int *)(s+28)=-1;*(int *)(s+32)=-1;*(int *)(DAT_02108c68+80)=0;*(int *)(s+108)=0;FUN_020324b0(s+108);}
