// FUN_020bec10 - readable. matched: src/arm9/FUN_020bec10.c
/* Assemble a collision interaction payload from rule and owner descriptors into target_node. */
#include "psz_upper_v7.h"

void ColPayload_BuildAndStore(s32 unused_ctx, UpperColResultNode *target_node, u8 kind_a,
                              const UpperVec2 *contact_vec, const UpperColRule *rule,
                              u8 kind_b, const UpperColOwner *owner)
{
    UpperColPayload draft_payload;
    UpperColPayload staged_payload;
    draft_payload.kind_a = kind_a;
    draft_payload.kind_b = kind_b;
    Vec2_Copy(&draft_payload.contact_vec, contact_vec);
    draft_payload.body.words[0] = rule->body_head;
    UPPER7_COPY_BLOCK32(&draft_payload.body.words[1], rule->block);
    draft_payload.rule_x = rule->rule_x;
    draft_payload.rule_y = rule->rule_y;
    draft_payload.owner_id = owner->owner_id;
    ColOwner_CopyTailVec(&draft_payload.tail_vec, &owner->tail_vec);
    staged_payload = draft_payload;
    target_node->data.kind_a = staged_payload.kind_a;
    target_node->data.kind_b = staged_payload.kind_b;
    target_node->data.pad_c = staged_payload.pad_c;
    target_node->data.pad_d = staged_payload.pad_d;
    target_node->data.contact_vec = staged_payload.contact_vec;
    target_node->data.body = staged_payload.body;
    target_node->data.rule_x = staged_payload.rule_x;
    target_node->data.rule_y = staged_payload.rule_y;
    target_node->data.owner_id = staged_payload.owner_id;
    target_node->data.tail_vec = staged_payload.tail_vec;
}
