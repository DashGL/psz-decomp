// FUN_020e9be4 @ 0x020e9be4 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch47-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// USA instruction-derived runtime/protocol leaf.
extern unsigned int DAT_0211e5e4;
unsigned int FUN_020e9be4(unsigned int index){return *(unsigned char *)(DAT_0211e5e4+index*48+28);}
