// FUN_overlay_12__0212bbc0 @ 0x0212bbc0 (0x48, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch27.json; original draft retained for referenced provenance.
// FUN_overlay_12__0212bbc0 @ 0x0212bbc0 (thumb)
// check: 2.0/sp2p3 target=0x48 candidate=0x48 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
extern unsigned char DAT_overlay_12__0213879c[];
extern void FUN_overlay_12__0212c6dc(void),FUN_overlay_12__02131b10(int),FUN_overlay_12__0212c694(const void *),FUN_overlay_12__02131ff8(void *,int),FUN_overlay_12__02131f88(void *);
void FUN_overlay_12__0212bbc0(int *self){if(self[16]==0){FUN_overlay_12__0212c6dc();FUN_overlay_12__02131b10(0);FUN_overlay_12__02131b10(1);FUN_overlay_12__02131b10(2);FUN_overlay_12__02131b10(3);FUN_overlay_12__0212c694((void *)((unsigned int)DAT_overlay_12__0213879c));FUN_overlay_12__02131ff8(self,1);self[16]=1;}else if(self[16]==4)FUN_overlay_12__02131f88(self);}
