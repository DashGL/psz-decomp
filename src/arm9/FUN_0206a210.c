// FUN_0206a210 @ 0x0206a210 (0x28, arm) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch32-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s -noThumb
// check: 2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// USA control and resource operations; helper return values retained.
extern unsigned char DAT_0211a140[];
extern void FUN_020673d4(unsigned int,unsigned int);
unsigned int FUN_0206a210(void){FUN_020673d4(*(unsigned int *)DAT_0211a140,4);return **(unsigned int * *)DAT_0211a140;}
