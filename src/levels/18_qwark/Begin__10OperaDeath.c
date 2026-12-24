/* Begin__10OperaDeath -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the death state: sets flag 0x8 of the enemy, starts its death animation
 * when it has one, and clears the finished flag.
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


extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__10OperaDeath(OperaDeath *self)
{
    Moby *moby = self->machine->moby;
    OperaDeathData *data = self->machine->data;

    moby->flags |= 8;
    if (self->config->deathAnim >= 0)
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->deathAnim, 0.125f, 0, 1, 0.0f);
    data->done = 0;
}
