/* AmoeboidSludgeSpawner_Update__FP4Mobyf -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the enemy wave of the spawner once the player is inside its trigger and
 * the controller has room for the wave, then removes the spawner.
 */

/* One enemy slot of the spawner. */
typedef struct EnemySlot {
    struct Moby *enemy;                     /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct ControllerState {
    EnemySlot slots[12];                    /* 0x00 */
} ControllerState;

typedef struct WaveState {
    char pad_00[0x68];
    unsigned char numEnemies;               /* 0x68 */
} WaveState;

typedef struct Moby {
    char pad_00[0x54];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
} Moby;

typedef struct SpawnerParams {
    void *trigger;                          /* 0x00 */
    Moby *alerted;                          /* 0x04 */
    Moby *controller;                       /* 0x08 */
    unsigned int maxEnemies;                /* 0x0C */
    Moby *wave;                             /* 0x10 */
} SpawnerParams;

typedef struct PLAYER {
    char pad_00[0x30];
    float pos[4];                           /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int flag);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const void *point);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

/* Counts the occupied enemy slots of a controller. */
static __inline__ unsigned int CountEnemies(const Moby *controller)
{
    const ControllerState *state = controller->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].enemy != 0) {
            count++;
        }
    }
    return count;
}

static __inline__ unsigned int GetWaveSize(const Moby *wave)
{
    return ((const WaveState *)wave->state)->numEnemies;
}

void AmoeboidSludgeSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    SpawnerParams *params = self->params;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, g_pActivePlayer->pos)) {
        if (CountEnemies(params->controller) <= params->maxEnemies - GetWaveSize(params->wave)) {
            EnemyWave_Start__FP4Mobyb(params->wave, 0);
            if (params->alerted != 0) {
                Alert_SetAlerted__FP4MobyPC4VEC3(params->alerted, g_pActivePlayer->pos);
            }
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
