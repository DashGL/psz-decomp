// Verified 2026-11-13: pinned 2.0/sp2p3, full extent 0x88, exact bytes and relocation targets.
//cpp
extern "C" {
extern void * DAT_02108cf4;
extern unsigned char DAT_020f6f54[];
}
struct Controller_02035490 {virtual ~Controller_02035490();char opaque[44];};
extern "C" {
// FUN_02035490 @ 0x02035490 (inventory code 0x7e, thumb)
// flags: -O4,s
/* USA ROM disassembly reconstruction, 2026-11-04, low-game batch 119.
 * Object identities are provisional. Evidence: scratch/coverage-low-game-b119/02035490.txt.
 */
extern void FUN_020ba8ac(void *);extern void FUN_0204b3ac(void *,unsigned int,unsigned int,unsigned int),FUN_020472bc(void *),FUN_0203528c(void *,unsigned int),FUN_02036eb8(void *),FUN_02040b48(void *),FUN_02074df4(void *),FUN_02072430(void *),FUN_02044258(void *),FUN_02043c5c(void *);char *FUN_02035490(char *s){void *p;*(unsigned int *)s=((unsigned int)DAT_020f6f54);if(*(void **)(s+140)){FUN_0204b3ac(*(void **)(s+140),0,0,0);FUN_020472bc(*(void **)(s+140));*(void **)(s+140)=0;}p=*(void **)(s+16);if(p){delete (Controller_02035490 *)p;*(void **)(s+16)=0;}FUN_0203528c(DAT_02108cf4,*(unsigned int *)(s+12));*(unsigned int *)(s+12)=~0u;FUN_02036eb8(s);FUN_02040b48(s);FUN_02074df4(s);FUN_02072430(s);FUN_02044258(s);FUN_02043c5c(s);FUN_020ba8ac(s);return s;}

}
