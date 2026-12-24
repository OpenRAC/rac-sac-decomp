/* MidgeSpawner_Update__FP4Mobyf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the time until the spawner is free again and detaches a finished poof effect.
 */

typedef struct EffectCallback {
    char pad_00[0x10];
} EffectCallback;

typedef struct SpawnerState {
    char pad_00[8];
    EffectCallback poof;            /* 0x08 */
    struct Moby *midge;             /* 0x18 */
    unsigned char poofDone;         /* 0x1C */
} SpawnerState;

typedef struct Moby {
    char pad_00[0x58];
    SpawnerState *state;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern int DetachEffect__14EffectCallbackP4Moby(EffectCallback *self, Moby *moby);

void MidgeSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    SpawnerState *state = self->state;

    self->timer -= dt;
    if (self->timer <= 0.0f) {
        self->timer = 0.0f;
    }
    if (state->poofDone) {
        DetachEffect__14EffectCallbackP4Moby(&state->poof, state->midge);
        state->poofDone = 0;
    }
}
