/* Level01DogDoor_Init__FP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the door's target and picks the random timings and swing values of the
 * dog door.
 */

typedef struct DogDoorValue {
    float field_00;
    float random;                   /* 0x04 */
} DogDoorValue;

typedef struct DogDoorState {
    DogDoorValue values[12];        /* 0x00 */
    float maxTime;                  /* 0x60 */
    float minTime;                  /* 0x64 */
} DogDoorState;

typedef struct Moby {
    char pad_00[0x58];
    DogDoorState *state;            /* 0x58 */
    char pad_5C[0x14];
    int target;                     /* 0x70 */
} Moby;

extern int rand(void);

static __inline__ float RandomFloat(float range)
{
    return (float)rand() * (1.0f / 2147483648.0f) * range;
}

int Level01DogDoor_Init__FP4Moby(Moby *self)
{
    DogDoorState *state = self->state;

    self->target = 0;
    state->minTime = RandomFloat(0.5f - 0.3f) + 0.3f;
    state->maxTime = state->minTime + 1.0f;
    state->values[0].random = RandomFloat(0.0f);
    state->values[1].random = RandomFloat(0.0f);
    state->values[2].random = RandomFloat(10.0f);
    state->values[3].random = RandomFloat(10.0f);
    state->values[4].random = RandomFloat(10.0f);
    state->values[5].random = RandomFloat(10.0f);
    state->values[6].random = RandomFloat(0.0f);
    state->values[7].random = RandomFloat(0.0f);
    state->values[8].random = RandomFloat(10.0f);
    state->values[9].random = RandomFloat(10.0f);
    state->values[10].random = RandomFloat(10.0f);
    state->values[11].random = RandomFloat(10.0f);
    return 1;
}
