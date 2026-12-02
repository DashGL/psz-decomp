// FUN_020c12fc - readable. matched: src/arm9/FUN_020c12fc.c
/* Zero self name/comment headers and reset all 64 embedded Wi-Fi friend records in a roster. */
#include <psz_engine_ext.h>

WifiRosterObj *WifiRoster_InitRecords(WifiRosterObj *roster)
{
    WifiFriendRecord *rec;
    WifiFriendRecord *rec_end;

    roster->self_name_first = 0;
    roster->self_comment_first = 0;
    rec = &roster->records[0];
    rec_end = &roster->records[WIFI_ROSTER_CAPACITY];
    do {
        rec->name_first = 0;
        rec->comment_first = 0;
        WifiFriendSubRecord_Reset(rec->sub_record);
        WifiFriendRecord_Reset(rec);
        rec++;
    } while (rec < rec_end);
    return roster;
}
