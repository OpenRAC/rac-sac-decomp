/* Update__10OperaDeathf -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the knockback of the dying enemy; when it ends, reports the death, hides
 * the enemy and spawns its sparkles.
 */

struct DeathSparklesParams;
struct DeathSparklesGhostParams;

typedef struct LaunchAnims {
    unsigned char start;            /* 0x0 */
    unsigned char loop;             /* 0x1 */
    unsigned char end;              /* 0x2 */
    unsigned char blend;            /* 0x3 */
} LaunchAnims;

typedef struct KnockbackConfig {
    char pad_00[0xC];
} KnockbackConfig;

typedef struct OperaDeathConfig {
    LaunchAnims anims;              /* 0x00 */
    int deathAnim;                  /* 0x04, negative without one */
    KnockbackConfig knockback;      /* 0x08 */
    float *speeds;                  /* 0x14, per damage strength */
    float *heights;                 /* 0x18, per damage strength */
    const struct DeathSparklesParams *sparkles;     /* 0x1C */
    const struct DeathSparklesGhostParams *ghosts;  /* 0x20 */
} OperaDeathConfig;

typedef struct KnockbackData {
    char pad_00[0x20];
} KnockbackData;

typedef struct OperaDeathData {
    KnockbackData knockback;        /* 0x00 */
    unsigned char phase;            /* 0x20 */
    unsigned char done;             /* 0x21 */
} OperaDeathData;

typedef struct Moby {
    char pad_00[0x58];
    struct Health *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    struct OperaDeath *current;     /* 0x04 */
    char pad_08[4];
    OperaDeathData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct OperaDeath {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x18];
    OperaDeathConfig *config;       /* 0x20 */
} OperaDeath;

extern int Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(
    KnockbackData *data, const KnockbackConfig *config, Moby *moby, void *result, unsigned char *phase,
    LaunchAnims anims);
extern void OperaController_NotifyEnemyDied__FP4Moby(Moby *enemy);
extern void DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(
    Moby *moby, const struct DeathSparklesParams *params, const struct DeathSparklesGhostParams *ghosts);

static __inline__ int UpdateKnockback(KnockbackData *data, const KnockbackConfig *config, Moby *moby, void *result,
                                      unsigned char *phase, LaunchAnims anims)
{
    return Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(data, config, moby, result,
                                                                                           phase, anims);
}

void Update__10OperaDeathf(OperaDeath *self, float deltaTime)
{
    OperaDeathData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    if (!data->done) {
        if (UpdateKnockback(&data->knockback, &self->config->knockback, moby, 0,
                            self->config->deathAnim >= 0 ? 0 : &data->phase, self->config->anims)) {
            OperaController_NotifyEnemyDied__FP4Moby(moby);
            moby->flags |= 0x40000;
            DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(
                moby, self->config->sparkles, self->config->ghosts);
            data->done = 1;
        }
    }
}
