// FUN_020698e8 - readable. matched: src/arm9/FUN_020698e8.c
/* Allocate a sound command node, populate its opcode and 4 arguments, and append it to the queue. */
#include <psz_nns_g3d.h>

void SND_PushCommand(s32 cmd_id, u32 val_a, u32 val_b, u32 val_c, u32 val_d)
{
    SndCommandNode *cmd_node = SND_AllocCommand(1);

    if (cmd_node == 0)
        return;
    cmd_node->id = cmd_id;
    cmd_node->word0 = val_a;
    cmd_node->word1 = val_b;
    cmd_node->word2 = val_c;
    cmd_node->word3 = val_d;
    SND_EnqueueCommand(cmd_node);
}
