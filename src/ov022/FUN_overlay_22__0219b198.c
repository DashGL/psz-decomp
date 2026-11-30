//cpp
// flags: -O4,s
class Obj;
typedef void (Obj::*Action)();
struct Entry { Action exit; int pad[5]; };
class Obj {
public:
    void *vtbl;
    unsigned pad[16];
    int state;
};
extern "C" {
extern void *DAT_overlay_22__021a1268[];
extern Entry DAT_overlay_22__021a127c[];
extern void *FUN_overlay_22__0219a048(void *);
extern void FUN_020ba8ac(void *);
}
extern "C" void *FUN_overlay_22__0219b198(Obj *self) {
    self->vtbl = DAT_overlay_22__021a1268;
    Action fn = DAT_overlay_22__021a127c[self->state].exit;
    if (fn) {
        (self->*fn)();
    }
    FUN_overlay_22__0219a048(self);
    FUN_020ba8ac(self);
    return self;
}
