/* Begin__10LaserSweep -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the laser sweep: plays its animation at a speed that depends on the
 * difficulty, clears the laser sound and turns the player's shadow on.
 */

typedef struct ApeInstance {
    char pad_00[0x130];
    unsigned long long flags;               /* 0x130 */
} ApeInstance;

typedef struct AnimLayer {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} AnimLayer;

typedef struct EnemyData {
    char pad_00[0x58];
    int field_58;                           /* 0x58 */
} EnemyData;

typedef struct Moby {
    char pad_00[0x48];
    AnimLayer *anim;                        /* 0x48 */
    ApeInstance *instance;                  /* 0x4C */
    char pad_50[8];
    EnemyData *data;                        /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct LaserSweepVars {
    char pad_00[0x28];
    int sound;                              /* 0x28 */
    unsigned char firing;                   /* 0x2C */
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

extern int G_invalidSoundHandle;
typedef struct PlayerPointer {
    PLAYER *player;
} PlayerPointer;

extern PlayerPointer g_pActivePlayer;

extern int LEVEL_GetDifficulty__Fv(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

/* Turns the shadow of an instance on or off. */
static __inline__ void SetShadowEnable(ApeInstance *instance, unsigned int enabled)
{
    instance->flags = (instance->flags & ~(1ULL << 49)) | ((unsigned long long)(enabled & 1) << 49);
}

void Begin__10LaserSweep(LaserSweep *self)
{
    Moby *moby = self->machine->moby;
    Moby *animated;
    LaserSweepVars *vars;
    ApeInstance *instance;

    moby->data->field_58 = 1;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
    animated = self->machine->moby;
    animated->anim->speed = (1.0f - LEVEL_GetDifficulty__Fv() * 0.1f) * 0.75f;
    vars = self->machine->vars;
    vars->firing = 0;
    vars->sound = G_invalidSoundHandle;
    instance = g_pActivePlayer.player->moby->instance;
    if (instance != 0) {
        SetShadowEnable(instance, 1);
    }
}
