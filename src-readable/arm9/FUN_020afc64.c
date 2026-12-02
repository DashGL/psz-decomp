// FUN_020afc64 - readable. matched: src/arm9/FUN_020afc64.c
/* Scan a linked list of boids within detection radius, recording neighbors and tracking the closest. */
#include <psz_ui_v3.h>

s32 BoidActor_FindNearestNeighbor(BoidActor *boid, BoidActor *candidate)
{
    BoidNeighborList_Reset(boid);
    while (candidate) {
        fx32 dist = BoidActor_MeasureDistance(boid, candidate);

        if (dist != BOID_DIST_SENTINEL) {
            BoidNeighborList_Push(boid, candidate);
            if (dist < boid->nearest_dist) {
                boid->nearest_dist = dist;
                boid->nearest_neighbor = candidate;
            }
        }
        candidate = candidate->next;
    }
    return boid->neighbor_count;
}
