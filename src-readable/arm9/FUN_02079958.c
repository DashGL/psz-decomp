// FUN_02079958 - readable. matched: src/arm9/FUN_02079958.c
/* Parse a completed quest resource buffer, mark the loader idle, and register the parsed payload. */
#include <psz_gameplay_v4.h>

void QuestResLoader_FinishLoad(QuestResLoader *loader)
{
    loader->parsed_data = Gp4_ResParseBuffer(loader->raw_buf);
    loader->load_state = QUEST_RES_STATE_IDLE;
    Gp4_QuestResRegisterParsed(loader->parsed_data);
}
