/* MidgeSpawnController_Init__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the controller; fails when it has no midge to copy.
 */

typedef struct SpawnParams {
    char pad_00[0x44];
    struct Moby *midge;             /* 0x44 */
} SpawnParams;

typedef struct SpawnState {
    char pad_00[8];
    unsigned int queued;            /* 0x08 */
    char pad_0C[0x80];
    unsigned char alarmsOn;         /* 0x8C */
} SpawnState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SpawnParams *params;            /* 0x54 */
    SpawnState *state;              /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

int MidgeSpawnController_Init__FP4Moby(Moby *self)
{
    SpawnState *state = self->state;

    if (self->params->midge == 0) {
        return 0;
    }
    self->mode = 0;
    state->queued = 0;
    state->alarmsOn = 0;
    self->timer = 2.0f;
    return 1;
}
