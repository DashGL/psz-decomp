// FUN_0204960c @ 0x0204960c (0xa8, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch10-manifest.json; original draft retained for referenced provenance.
// FUN_0204960c @ 0x0204960c (inventory code 0xa2, thumb)
// check: 2.0/sp2p3 target=0xa8 candidate=0xa8 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM disassembly reconstruction, 2026-11-04, low-game batch 64.
 * Object identities are provisional. Evidence: scratch/coverage-low-game-b64/0204960c.txt.
 */
extern unsigned char DAT_020f9034[];
extern void FUN_0204734c(void *);extern void FUN_020bf6e0(void *,void *,int,int,int);extern void FUN_020c0488(void *);
char *FUN_0204960c(char *s){FUN_0204734c(s);*(unsigned int *)s=((unsigned int)DAT_020f9034);*(int *)(s+260)=0;*(int *)(s+264)=0;*(int *)(s+268)=0;*(short *)(s+272)=0;*(short *)(s+274)=0;*(short *)(s+276)=0;*(short *)(s+278)=4096;*(int *)(s+280)=0;*(int *)(s+284)=0;*(int *)(s+288)=0;*(int *)(s+292)=0;*(int *)(s+296)=0;*(short *)(s+300)=0;*(int *)(s+400)=-1;*(int *)(s+404)=0;*(int *)(s+408)=0;*(int *)(s+304)=0;*(int *)(s+308)=0;FUN_020bf6e0(s+312,s+304,0,0,0);FUN_020c0488(s+348);return s;}
