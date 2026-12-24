/* HandleDamage__10OperaDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a hit for the death state: a lethal one enters the state, launches the
 * enemy and notifies the ticket manager. Returns 3 when the enemy dies, 0 when it is already
 * dying and -1 when the damage is left to others.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Health {
    float value;                    /* 0x00 */
} Health;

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

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, OperaDeath *state);
extern void Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(
    KnockbackData *data, Moby *moby, float speed, float height, const VEC4 *position, const VEC4 *direction,
    Moby *attacker, unsigned char *phase, LaunchAnims anims);
extern void OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(Moby *moby, int type, Moby *attacker);

static __inline__ void StartKnockback(KnockbackData *data, Moby *moby, const float *speed, const float *height,
                                      const VEC4 *position, const VEC4 *direction, Moby *attacker,
                                      unsigned char *phase, LaunchAnims anims)
{
    Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(data, moby, *speed, *height, position,
                                                                           direction, attacker, phase, anims);
}

int HandleDamage__10OperaDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    OperaDeath *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction,
    Moby *attacker)
{
    Moby *moby = self->machine->moby;
    OperaDeathData *data = self->machine->data;
    Health *health = moby->state;

    if (self->machine->current == self)
        return 0;
    if (health->value - damage > 0.0f)
        return -1;
    SetActiveState__12StateMachineP5State(self->machine, self);
    StartKnockback(&data->knockback, moby, &self->config->speeds[strength], &self->config->heights[strength],
                   position, direction, attacker, self->config->deathAnim >= 0 ? 0 : &data->phase,
                   self->config->anims);
    OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(moby, type, attacker);
    return 3;
}
