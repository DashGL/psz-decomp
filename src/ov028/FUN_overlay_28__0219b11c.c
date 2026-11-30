// FUN_overlay_28__0219b11c @ 0x0219b11c (0xb0, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch4.json; original draft retained for referenced provenance.
// FUN_overlay_28__0219b11c @ 0x0219b11c (code 0xac, full extent 0xb0, thumb)
// check: vers=2.0/sp2p3 target=0xb0 candidate=0xb0 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-05. Complete lifecycle/cleanup logic.
 * ABI evidence: notes/sessions/coverage-overlays-2026-11-05-batch469.md.
 */
extern unsigned char DAT_overlay_28__0219c390[];
extern void FUN_02037760(void *);extern void *FUN_020ba894(unsigned);extern void *FUN_overlay_28__0219b1cc(void *);extern void *FUN_overlay_28__0219b1e0(void *);extern void *FUN_overlay_28__0219b1f4(void *);extern void *FUN_overlay_28__0219b208(void *);extern void *FUN_overlay_28__0219b21c(void *);extern void *FUN_overlay_28__0219b230(void *);extern void *FUN_overlay_28__0219b244(void *);extern void *FUN_overlay_28__0219b258(void *);
void * FUN_overlay_28__0219b11c(int *self) { void *p;FUN_02037760(self);self[0]=((unsigned int)DAT_overlay_28__0219c390);self[12]=0;self[13]=0;self[14]=0;self[15]=0;self[16]=0;self[17]=0;self[18]=0;self[19]=0;self[20]=-1;self[21]=0;self[22]=0;self[23]=0;p=FUN_020ba894(12);if(p)p=FUN_overlay_28__0219b1cc(p);self[12]=(int)p;p=FUN_020ba894(40);if(p)p=FUN_overlay_28__0219b1e0(p);self[13]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_28__0219b1f4(p);self[14]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_28__0219b208(p);self[15]=(int)p;p=FUN_020ba894(40);if(p)p=FUN_overlay_28__0219b21c(p);self[16]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_28__0219b230(p);self[17]=(int)p;p=FUN_020ba894(20);if(p)p=FUN_overlay_28__0219b244(p);self[18]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_28__0219b258(p);self[19]=(int)p;return self; }
