// FUN_overlay_23__02198fb0 @ 0x02198fb0 (0x9c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch5.json; original draft retained for referenced provenance.
// FUN_overlay_23__02198fb0 @ 0x02198fb0 (code 0x96, pool extent 0x9c, thumb)
// check: vers=2.0/sp2p3 target=0x9c candidate=0x9c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 23 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize controller state and allocate its concrete child states.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_23__0219d72c[];
extern void *FUN_02037760(void *);extern void *FUN_020ba894(unsigned int);extern void *FUN_overlay_23__0219904c(void *);extern void *FUN_overlay_23__02199060(void *);extern void *FUN_overlay_23__02199074(void *);extern void *FUN_overlay_23__02199088(void *);extern void *FUN_overlay_23__0219909c(void *);extern void *FUN_overlay_23__021990b0(void *);extern void *FUN_overlay_23__021990c4(void *);
void *FUN_overlay_23__02198fb0(int *self){void *p;FUN_02037760(self);self[0]=((unsigned int)DAT_overlay_23__0219d72c);self[12]=0;self[13]=0;self[14]=0;self[15]=0;self[16]=0;self[17]=0;self[18]=0;self[19]=0;self[20]=-1;p=FUN_020ba894(12);if(p)p=FUN_overlay_23__0219904c(p);self[12]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_23__02199060(p);self[13]=(int)p;p=FUN_020ba894(28);if(p)p=FUN_overlay_23__02199074(p);self[14]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_23__02199088(p);self[15]=(int)p;p=FUN_020ba894(24);if(p)p=FUN_overlay_23__0219909c(p);self[16]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_23__021990b0(p);self[17]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_23__021990c4(p);self[18]=(int)p;return self;}
