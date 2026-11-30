// FUN_overlay_12__0212e4d0 @ 0x0212e4d0 (0x5c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch27.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212e4d0 @ 0x0212e4d0 (thumb)
// check: 2.0/sp2p3 target=0x5c candidate=0x5c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-05. Complete CFG and concrete ABI; constructor slot56 resolves receiver-only29cf8. */
extern int DAT_overlay_12__0213e20c;
extern unsigned char DAT_overlay_12__021387ec[];
extern void FUN_overlay_12__0212c9a0(void),FUN_overlay_12__02131b10(int),FUN_overlay_12__0212c694(void *),FUN_overlay_12__02131ff8(void *,int),FUN_overlay_12__02131abc(void),FUN_overlay_12__02131f88(void *);void FUN_overlay_12__0212e4d0(int *s){if(s[16]==0){FUN_overlay_12__0212c9a0();FUN_overlay_12__02131b10(0);FUN_overlay_12__02131b10(1);FUN_overlay_12__02131b10(4);FUN_overlay_12__0212c694((void *)((unsigned int)DAT_overlay_12__021387ec));FUN_overlay_12__02131ff8(s,1);DAT_overlay_12__0213e20c=s[2];s[16]=1;}else if(s[16]==2){FUN_overlay_12__02131abc();DAT_overlay_12__0213e20c=-1;FUN_overlay_12__02131f88(s);}}
