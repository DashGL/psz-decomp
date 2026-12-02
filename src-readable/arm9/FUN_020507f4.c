// FUN_020507f4 - readable. matched: src/arm9/FUN_020507f4.c
/* Classify a room descriptor into a special stage-object theme index (0..12, or -1). */
#include <psz_object.h>

extern int FUN_0206d36c(const int *, int *);
extern int FUN_0206d3dc(const int *, int *);
extern int FUN_0206d47c(const int *);

int StageObject_ClassifyRoomKind(void *unused, const int *room_desc)
{
    int result = -1;
    int first = room_desc[0];
    int second = room_desc[1];
    int area_kind = -1;
    int boss_kind = -1;

    if (FUN_0206d36c(room_desc, &area_kind)) {
        if (!area_kind)
            result = 0;
        else if (area_kind == 1)
            result = 1;
        else if (area_kind == 2)
            result = 2;
        else if (area_kind == 3)
            result = 3;
    } else if (FUN_0206d3dc(room_desc, &boss_kind)) {
        switch (boss_kind) {
        case 0:
            result = 9;
            break;
        case 5:
            result = 10;
            break;
        case 4:
            result = 11;
            break;
        case 1:
        case 2:
        case 3:
            result = 12;
            break;
        }
    } else if (second == 1)
        result = 5;
    else {
        int third = room_desc[2];

        if (second == 3) {
            if (first == 2)
                result = 7;
            else if (first == 5)
                result = 8;
            else
                result = 6;
        } else {
            u32 third_off = third - 5;
            if (third_off <= 1)
                result = 4;
            else if (FUN_0206d47c(room_desc))
                result = 6;
        }
    }
    return result;
}
