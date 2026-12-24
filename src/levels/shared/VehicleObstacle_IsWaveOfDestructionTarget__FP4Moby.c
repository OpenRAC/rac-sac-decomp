/* VehicleObstacle_IsWaveOfDestructionTarget__FP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the wave of destruction may hit the obstacle: it must have shrapnel or
 * only look breakable, and be one of the listed kinds.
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

extern int *D_L08_001F06E8;
extern int VehicleObstacle_IsFakeBreakable__FP4Moby(Moby *self);

int VehicleObstacle_IsWaveOfDestructionTarget__FP4Moby(Moby *self)
{
    ObstacleState *state = self->state;

    if (D_L08_001F06E8[self->form] == 0 && !VehicleObstacle_IsFakeBreakable__FP4Moby(self))
        return 0;
    switch (state->config->id) {
    case 0x0F0B1AD6:
    case 0x0CD121EA:
    case 0x0DDBCECD:
    case 0xB680F34B:
    case 0x2580AB61:
    case 0xCEA4416D:
        return 1;
    default:
        return 0;
    }
}
