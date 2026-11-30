// FUN_overlay_24__0219b6a0 @ 0x0219b6a0 (0x9c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch4.json; original draft retained for referenced provenance.
// FUN_overlay_24__0219b6a0 @ 0x0219b6a0 (code 0x96, pool extent 0x9c, thumb)
// check: vers=2.0/sp2p3 target=0x9c candidate=0x9c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 24 reconstruction from extracted module bytes, 2026-11-04.
 * Construct a state controller and allocate seven concrete child states.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_24__0219c868[];
extern void *FUN_02037760(void *);extern void *FUN_020ba894(unsigned int);extern void *FUN_overlay_24__0219b73c(void *);extern void *FUN_overlay_24__0219b750(void *);extern void *FUN_overlay_24__0219b764(void *);extern void *FUN_overlay_24__0219b778(void *);extern void *FUN_overlay_24__0219b78c(void *);extern void *FUN_overlay_24__0219b7a0(void *);extern void *FUN_overlay_24__0219b7b4(void *);
void *FUN_overlay_24__0219b6a0(int *self){void *p;FUN_02037760(self);self[0]=((unsigned int)DAT_overlay_24__0219c868);self[12]=0;self[13]=0;self[14]=0;self[15]=0;self[16]=0;self[17]=0;self[18]=0;self[19]=-1;self[20]=0;p=FUN_020ba894(24);if(p)p=FUN_overlay_24__0219b73c(p);self[12]=(int)p;p=FUN_020ba894(36);if(p)p=FUN_overlay_24__0219b750(p);self[13]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_24__0219b764(p);self[15]=(int)p;p=FUN_020ba894(20);if(p)p=FUN_overlay_24__0219b778(p);self[14]=(int)p;p=FUN_020ba894(36);if(p)p=FUN_overlay_24__0219b78c(p);self[16]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_24__0219b7a0(p);self[17]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_24__0219b7b4(p);self[18]=(int)p;return self;}
