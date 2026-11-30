// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x44, exact bytes and relocation targets.
//cpp
// flags: -O4,s
// Scope evidence: ROM copies an eight-byte member pointer, tests its function
// word, arithmetic-shifts the receiver adjustment and tests its virtual bit.
// Concrete table records and original/native source proof are in the session record.
class Scope_overlay_23__02198f68 {};
typedef void (Scope_overlay_23__02198f68::*Action)(const signed char *);
extern "C" Action DAT_overlay_23__0219d70c[];
extern "C" void FUN_overlay_23__02198f68(Scope_overlay_23__02198f68 *self,const signed char *packet) {
 int kind=packet[8]; Action action;
 if(kind<0 || kind>=1)return;
 action=DAT_overlay_23__0219d70c[kind];
 if(!action)return;
 (self->*action)(packet);
}
