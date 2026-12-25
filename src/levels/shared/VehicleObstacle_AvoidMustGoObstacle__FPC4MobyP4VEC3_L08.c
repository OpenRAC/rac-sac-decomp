/* VehicleObstacle_AvoidMustGoObstacle__FPC4MobyP4VEC3 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a position sideways out of the inner part of an obstacle, to the side it is
 * already on.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ObstacleState {
    char pad_00[0xD0];
    VEC3 innerPos;                  /* 0xD0 */
    char pad_DC[0xF0];
    float sideLength;               /* 0x1CC */
} ObstacleState;

typedef struct Moby {
    char pad_00[0x58];
    ObstacleState *state;           /* 0x58 */
} Moby;

void VehicleObstacle_AvoidMustGoObstacle__FPC4MobyP4VEC3(const Moby *self, VEC3 *pos)
{
    ObstacleState *state = self->state;
    float center = state->innerPos.x;
    float edge;

    if (pos->x < center) {
        edge = center - state->sideLength;
        if (pos->x > edge)
            pos->x = edge;
    } else {
        edge = center + state->sideLength;
        if (pos->x < edge)
            pos->x = edge;
    }
}
