/* VehicleObstacle_IsFakeBreakable__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the obstacle is one of the kinds that only look breakable.
 */

typedef struct ObstacleConfig {
    unsigned int id;                /* 0x00 */
    int reaction;                   /* 0x04 */
} ObstacleConfig;

typedef struct ObstacleState {
    char pad_00[0xC];
    ObstacleConfig *config;         /* 0x0C */
} ObstacleState;

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    ObstacleState *state;           /* 0x58 */
} Moby;

int VehicleObstacle_IsFakeBreakable__FP4Moby(Moby *self)
{
    switch (self->state->config->id) {
    case 0x282561D9:
    case 0x0F0B1AD6:
    case 0x09ABCB5C:
    case 0x1A145E65:
    case 0x1BB29D4E:
    case 0x61C6B59D:
    case 0x41049A83:
    case 0x831D0FDF:
    case 0xFDFD38B9:
        return 1;
    default:
        return 0;
    }
}
