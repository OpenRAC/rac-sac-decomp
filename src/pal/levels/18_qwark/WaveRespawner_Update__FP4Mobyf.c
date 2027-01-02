/* WaveRespawner_Update__FP4Mobyf -- 240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Stops when the linked moby is gone; otherwise, while the player is inside the
 * trigger, spawns a wave each time the delay is over and few enemies are left.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;          /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;    /* 0x00 */
} TriggerLink;

typedef struct WaveRespawnerParams {
    MobyLink wave;              /* 0x00 */
    MobyLink stopper;           /* 0x04 */
    MobyLink counter;           /* 0x08 */
    unsigned int maxAlive;      /* 0x0C */
    float delay;                /* 0x10 */
    TriggerLink trigger;        /* 0x14 */
    char pad_18[0x20 - 0x18];
    MobyLink enemies[8];        /* 0x20 */
} WaveRespawnerParams;

typedef struct EnemyWaveSlot {
    struct Moby *moby;          /* 0x00 */
    char pad_04[0x20 - 0x04];
} EnemyWaveSlot;

typedef struct EnemyWaveState {
    EnemyWaveSlot slots[12];    /* 0x00 */
} EnemyWaveState;

typedef struct Moby {
    char pad_00[0x54];
    WaveRespawnerParams *params;    /* 0x54 */
    EnemyWaveState *state;      /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
} Moby;

extern void WaveRespawner_Stop__FP4Moby(Moby *moby);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern void WaveRespawner_SpawnWave__FP4Moby(Moby *moby);

static __inline__ unsigned int CountEnemies(const Moby *wave)
{
    EnemyWaveState *state = wave->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

void WaveRespawner_Update__FP4Mobyf(Moby *moby, float dt)
{
    WaveRespawnerParams *params = moby->params;

    if (params->stopper.moby != 0 && !(params->stopper.moby->flags & 1)) {
        WaveRespawner_Stop__FP4Moby(moby);
        return;
    }
    if (params->trigger.trigger == 0 || GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger.trigger)) {
        moby->timer += 1.0f / 25.0f;
        if (moby->timer >= params->delay) {
            if (params->counter.moby != 0) {
                if (CountEnemies(params->counter.moby) > params->maxAlive) {
                    return;
                }
                WaveRespawner_SpawnWave__FP4Moby(moby);
                moby->timer = 0.0f;
            }
        }
    }
}
