// FUN_020eb828 @ 0x020eb828 (0x10, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch48-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0x10 candidate=0x10 words=0 exact_bytes=0 bad_relocs=0
// USA game static initialization; constructor calls and scalar returns retained.
extern unsigned char DAT_0211a680[];
extern unsigned int FUN_020963b0(unsigned int);
unsigned int FUN_020eb828(void){return FUN_020963b0(((unsigned int)DAT_0211a680));}
