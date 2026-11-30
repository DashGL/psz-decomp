// FUN_overlay_28__0219a2d0 @ 0x0219a2d0 (0x88, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch5.json; original draft retained for referenced provenance.
// FUN_overlay_28__0219a2d0 @ 0x0219a2d0 (code 0x84, pool extent 0x88, thumb)
// check: vers=2.0/sp2p3 target=0x88 candidate=0x88 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 28 reconstruction from extracted module bytes, 2026-11-04.
 * Construct a state controller and allocate six concrete child states.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_28__0219c23c[];
extern void *FUN_02037760(void *);extern void *FUN_020ba894(unsigned int);extern void *FUN_overlay_28__0219a358(void *);extern void *FUN_overlay_28__0219a36c(void *);extern void *FUN_overlay_28__0219a380(void *);extern void *FUN_overlay_28__0219a394(void *);extern void *FUN_overlay_28__0219a2b0(void *);extern void *FUN_overlay_28__0219a3a8(void *);
void *FUN_overlay_28__0219a2d0(int *self){void *p;FUN_02037760(self);self[0]=((unsigned int)DAT_overlay_28__0219c23c);self[12]=0;self[13]=0;self[14]=0;self[15]=0;self[16]=0;self[17]=0;self[18]=-1;self[19]=0;p=FUN_020ba894(16);if(p)p=FUN_overlay_28__0219a358(p);self[12]=(int)p;p=FUN_020ba894(24);if(p)p=FUN_overlay_28__0219a36c(p);self[13]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_28__0219a380(p);self[14]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_28__0219a394(p);self[15]=(int)p;p=FUN_020ba894(28);if(p)p=FUN_overlay_28__0219a2b0(p);self[16]=(int)p;p=FUN_020ba894(28);if(p)p=FUN_overlay_28__0219a3a8(p);self[17]=(int)p;return self;}
