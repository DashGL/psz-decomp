// FUN_overlay_26__02197f80 @ 0x02197f80 (0x9c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch4.json; original draft retained for referenced provenance.
// FUN_overlay_26__02197f80 @ 0x02197f80 (code 0x96, pool extent 0x9c, thumb)
// check: vers=2.0/sp2p3 target=0x9c candidate=0x9c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 26 reconstruction from extracted module bytes, 2026-11-04.
 * Construct a state controller and allocate seven concrete child states.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_26__0219b2c8[];
extern void *FUN_02037760(void *);extern void *FUN_020ba894(unsigned int);extern void *FUN_overlay_26__0219801c(void *);extern void *FUN_overlay_26__02198040(void *);extern void *FUN_overlay_26__02198054(void *);extern void *FUN_overlay_26__02198068(void *);extern void *FUN_overlay_26__0219807c(void *);extern void *FUN_overlay_26__02198090(void *);extern void *FUN_overlay_26__021980a4(void *);
void *FUN_overlay_26__02197f80(int *self){void *p;FUN_02037760(self);self[0]=((unsigned int)DAT_overlay_26__0219b2c8);self[12]=0;self[13]=0;self[14]=0;self[15]=0;self[16]=0;self[17]=0;self[18]=0;self[19]=0;self[20]=-1;p=FUN_020ba894(12);if(p)p=FUN_overlay_26__0219801c(p);self[12]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_26__02198040(p);self[13]=(int)p;p=FUN_020ba894(12);if(p)p=FUN_overlay_26__02198054(p);self[14]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_26__02198068(p);self[15]=(int)p;p=FUN_020ba894(24);if(p)p=FUN_overlay_26__0219807c(p);self[16]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_26__02198090(p);self[17]=(int)p;p=FUN_020ba894(16);if(p)p=FUN_overlay_26__021980a4(p);self[18]=(int)p;return self;}
