// FUN_0206beb8 @ 0x0206beb8 (0x18, arm) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch33-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s -noThumb
// check: 2.0/sp2p3 target=0x18 candidate=0x18 words=0 exact_bytes=0 bad_relocs=0
// USA record and vector operations; alias-sensitive load/store order retained.
extern unsigned char DAT_0211a18c[];
extern unsigned int FUN_0206bde8(unsigned int,unsigned int);
unsigned int FUN_0206beb8(unsigned int node){return FUN_0206bde8(((unsigned int)DAT_0211a18c),node);}
