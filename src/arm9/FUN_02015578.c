// FUN_02015578 @ 0x02015578 (0x40, arm) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch43-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s -noThumb
// check: 2.0/sp2p3 target=0x40 candidate=0x40 words=0 exact_bytes=0 bad_relocs=0
// USA graphics/list setup adapters; full ABI/extent evidence in root batch252.
extern int DAT_02105714;
extern unsigned char DAT_020ebf24[];
extern char *FUN_02015094(void *,int,int);extern void FUN_02015440(int,int,int,int,int);void FUN_02015578(int a,int width,int height,int d,int e){char *p=FUN_02015094((void *)((unsigned int)DAT_020ebf24),width,height);FUN_02015440(a,*(unsigned short *)(p+4),DAT_02105714,d,e);}
