/* Arena2SwarmSpawner_Init__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the swarm spawner and tells each of its caps which slot it has.
 */

typedef struct {
    char pad_00[8];
    int index; /* 0x08 */
} CapParams;

typedef struct {
    char pad_00[0x54];
    CapParams *params; /* 0x54 */
} CapMoby;

typedef struct {
    char pad_00[0x10];
    CapMoby *caps[4]; /* 0x10 */
} SpawnerParams;

typedef struct {
    int field_00; /* 0x00 */
    int field_04; /* 0x04 */
    char pad_08[4];
    unsigned int field_0C; /* 0x0C */
    int field_10; /* 0x10 */
    int field_14; /* 0x14 */
    unsigned char capBroken[4]; /* 0x18 */
} SpawnerState;

typedef struct {
    char pad_00[0x54];
    SpawnerParams *params; /* 0x54 */
    SpawnerState *state; /* 0x58 */
    char pad_5C[0x14];
    int target; /* 0x70 */
} Moby;

extern int D_L09_00292BF0;

int Arena2SwarmSpawner_Init__FP4Moby(Moby *self)
{
    SpawnerState *state = self->state;
    SpawnerParams *params = self->params;
    unsigned int i;

    state->field_00 = 0;
    state->field_04 = 0;
    for (i = 0; i < 4; i++) {
        state->capBroken[i] = 0;
        if (params->caps[i] != 0) {
            params->caps[i]->params->index = i;
        }
    }
    state->field_0C = 0xFFFFFFFF;
    state->field_14 = 0;
    state->field_10 = 0;
    self->target = 0;
    D_L09_00292BF0 = 0;
    return 1;
}
