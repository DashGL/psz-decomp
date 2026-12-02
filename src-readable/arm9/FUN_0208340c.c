// FUN_0208340c - readable. matched: src/arm9/FUN_0208340c.c
/* Spend a nonzero generation budget amount from remaining into consumed, or decrement reserve steps. */
#include <psz_gameplay_v2.h>

void RoomGenBudget_Consume(RoomGenBudget *budget, u32 spend_amount)
{
    if (spend_amount) {
        if (budget->remaining >= spend_amount) {
            budget->remaining -= spend_amount;
            budget->consumed += spend_amount;
        }
    } else if (budget->reserve_steps)
        budget->reserve_steps--;
}
