// FUN_020eb67c @ 0x020eb67c (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch47-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// USA game static initialization; constructor call retains its void contract.
extern unsigned char DAT_020fb1d4[];
extern void FUN_02042960(unsigned int,unsigned int);
void FUN_020eb67c(void){FUN_02042960(((unsigned int)DAT_020fb1d4),16384);}
