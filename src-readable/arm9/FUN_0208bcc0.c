// FUN_0208bcc0 - readable. matched: src/arm9/FUN_0208bcc0.c
/* Clear and virtually destroy the owned text box inside a HudTextOverlay instance. */
#include <psz_net_ext.h>

HudTextOverlay *HudTextOverlay_Dtor(HudTextOverlay *overlay)
{
    DeletingObj *owned_box;

    HudTextBox_Clear(overlay->text_box, 0);
    owned_box = overlay->text_box;
    if (owned_box) {
        if (owned_box)
            owned_box->vtable->deleting_dtor(owned_box);
        overlay->text_box = 0;
    }
    return overlay;
}
