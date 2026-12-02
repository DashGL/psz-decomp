// FUN_0209e3cc - readable. matched: src/arm9/FUN_0209e3cc.c
/* Complete a FieldHudPrompt when its cooldown slot is inactive and record its result bit. */
#include <psz_world_fx.h>

void FieldHud_TryCompletePrompt(FieldHudPrompt *prompt)
{
    FieldHudPromptOwner *owner_ctx = prompt->owner;

    if (!NpcCooldownGrid_IsActive(&owner_ctx->chat_box->cooldown_grid,
                                  *owner_ctx->player_slot_ptr, prompt->prompt_id)) {
        prompt->owner->active_flag = 0;
        if (prompt->prompt_id == FIELD_HUD_PROMPT_SPECIAL_ID)
            prompt->owner->result_flags |= FIELD_HUD_RESULT_FLAG_SPECIAL;
        else
            prompt->owner->result_flags |= FIELD_HUD_RESULT_FLAG_NORMAL;
    }
}
