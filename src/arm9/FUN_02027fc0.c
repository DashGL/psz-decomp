// FUN_02027fc0 @ 0x02027fc0 (0x24, arm) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch23-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s -noThumb
// check: 2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// USA list and record adapters; full ABI/extent evidence in root batch251.
extern unsigned char DAT_021088f0[];
extern void *FUN_02027f48(void *,void *);int FUN_02027fc0(void *p){return FUN_02027f48((void *)((unsigned int)DAT_021088f0),p)!=0;}
