// FUN_02070804 - readable. matched: src/arm9/FUN_02070804.c
/* Forward an action lookup query for the actor using the default query mode. */
#include <psz_action_ui.h>

int PlayerAction_QueryDefault(void *actor, void *query_key)
{
    return ActionActor_QueryWithMode(actor, query_key, ACTION_QUERY_MODE_DEFAULT);
}
