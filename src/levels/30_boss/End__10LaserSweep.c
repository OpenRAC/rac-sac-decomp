/* End__10LaserSweep -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the laser sound and counts the sweep. After the third one it tells the
 * fight controller that the suit shuts down and turns the player's shadow on.
 */

typedef struct ApeInstance {
    char pad_00[0x130];
    unsigned long long flags;               /* 0x130 */
} ApeInstance;

struct Moby;

typedef struct EnemyData {
    char pad_00[0x84];
    int sweepCount;                         /* 0x84 */
} EnemyData;

typedef struct EnemyParams {
    char pad_00[0x38];
    struct Moby *controller;                /* 0x38 */
} EnemyParams;

typedef struct Moby {
    char pad_00[0x4C];
    ApeInstance *instance;                  /* 0x4C */
    char pad_50[4];
    EnemyParams *params;                    /* 0x54 */
    EnemyData *data;                        /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct LaserSweepVars {
    char pad_00[0x28];
    int sound;                              /* 0x28 */
} LaserSweepVars;

typedef struct StateMachine {
    char pad_00[0x0C];
    LaserSweepVars *vars;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct LaserSweep {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} LaserSweep;

typedef struct PlayerPointer {
    PLAYER *player;
} PlayerPointer;

extern PlayerPointer g_pActivePlayer;

extern void MOBY_StopSound__FUi(unsigned int handle);
extern void FinalBossFightController_NotifySuitDeactivating__FP4Moby(Moby *moby);

/* Turns the shadow of an instance on or off. */
static __inline__ void SetShadowEnable(ApeInstance *instance, unsigned int enabled)
{
    instance->flags = (instance->flags & ~(1ULL << 49)) | ((unsigned long long)(enabled & 1) << 49);
}

void End__10LaserSweep(LaserSweep *self)
{
    LaserSweepVars *vars = self->machine->vars;
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;

    MOBY_StopSound__FUi(vars->sound);
    data->sweepCount++;
    if (data->sweepCount >= 3) {
        ApeInstance *instance;

        FinalBossFightController_NotifySuitDeactivating__FP4Moby(moby->params->controller);
        data->sweepCount = 0;
        instance = g_pActivePlayer.player->moby->instance;
        if (instance != 0) {
            SetShadowEnable(instance, 1);
        }
    }
}
