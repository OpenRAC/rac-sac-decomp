/* GBArena_UpdateWait__FP4MobyN20b -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits between two waves of the arena: starts the next wave once few enough
 * enemies are left or its timer ran out, and ends the fight after the last one.
 */

struct Moby;

typedef struct ArenaWaveProps {
    int unk_00;                     /* 0x00 */
    struct Moby *nextWave;          /* 0x04 */
    unsigned int enemiesLeft;       /* 0x08 */
} ArenaWaveProps;

typedef struct ArenaEnemySlot {
    struct Moby *enemy;             /* 0x00 */
    char pad_04[0x1C];
} ArenaEnemySlot;

typedef struct ArenaSpawnerState {
    ArenaEnemySlot slots[12];       /* 0x000 */
    char pad_180[8];
    unsigned int pendingCount;      /* 0x188 */
} ArenaSpawnerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    ArenaWaveProps *params;         /* 0x54 */
    ArenaSpawnerState *state;       /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern unsigned int ArenaWave_GetNextWaveCount__FP4Moby(Moby *self);
extern void ArenaWave_StartWave__FP4Moby(Moby *self);

/* Runs a wave timer down to one frame and leaves it there; zero means no timer. */
static __inline__ float CountDown(Moby *wave)
{
    if (wave->timer == 0.0f)
        return 0.0f;
    wave->timer -= 1.0f;
    if (wave->timer < 1.0f)
        wave->timer = 1.0f;
    return wave->timer;
}

Moby *GBArena_UpdateWait__FP4MobyN20b(Moby *self, Moby *wave, Moby *spawner, int isLastWave)
{
    ArenaWaveProps *props = wave->params;
    Moby *nextWave = props->nextWave;
    unsigned int enemiesLeft = props->enemiesLeft;
    unsigned int nextCount = ArenaWave_GetNextWaveCount__FP4Moby(wave);
    ArenaSpawnerState *state = spawner->state;
    unsigned int count = 0;
    unsigned int i;
    unsigned int remaining;
    float timer;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].enemy != 0)
            count++;
    }
    remaining = count + state->pendingCount;

    timer = CountDown(wave);

    if (nextWave != 0 && 12 - remaining >= nextCount && (remaining <= enemiesLeft || timer == 1.0f)) {
        self->mode = 4;
        ArenaWave_StartWave__FP4Moby(nextWave);
        return nextWave;
    }
    if (remaining == 0 && isLastWave) {
        self->mode = 6;
        return 0;
    }
    return wave;
}
