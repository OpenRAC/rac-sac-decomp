/* HandleDamage__14BasicKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage of the accepted types and strengths and starts the knockback.
 * Returns 2 when the moby survives, 3 when the knockback leads to its death and
 * -1 when the damage is left to others.
 */

typedef struct LaunchAnims {
    unsigned char start;        /* 0x0 */
    unsigned char loop;         /* 0x1 */
    unsigned char end;          /* 0x2 */
    unsigned char blend;        /* 0x3, in hundredths */
} LaunchAnims;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Health {
    float value;                /* 0x00 */
} Health;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *mobyClass;       /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    void *state;                /* 0x58 */
} Moby;

typedef struct KnockbackData {
    char pad_00[0x20];
} KnockbackData;

typedef struct KnockbackConfig {
    char pad_00[0x10];
} KnockbackConfig;

typedef struct BasicKnockbackConfig {
    LaunchAnims anims;          /* 0x00 */
    unsigned int minInterval;   /* 0x04 */
    unsigned int recoverTime;   /* 0x08 */
    KnockbackConfig knockback;  /* 0x0C */
    float *speeds;              /* 0x1C, per damage strength */
    float *heights;             /* 0x20, per damage strength */
    unsigned int typeMask;      /* 0x24 */
    unsigned int strengthMask;  /* 0x28 */
    float minHealth;            /* 0x2C */
} BasicKnockbackConfig;

struct StateMachine;

typedef struct BasicKnockback {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
    const void *vtable;             /* 0x08 */
    BasicKnockbackConfig *config;   /* 0x0C */
    KnockbackData data;             /* 0x10 */
    char field_30[8];               /* 0x30 */
    struct BasicKnockback *deathState;  /* 0x38 */
    unsigned int field_3C;          /* 0x3C */
    unsigned int lastFrame;         /* 0x40 */
    unsigned char done;             /* 0x44 */
    unsigned char phase;            /* 0x45, 0xFF without animations */
} BasicKnockback;

typedef struct StateMachine {
    char pad_00[4];
    BasicKnockback *current;    /* 0x04 */
    char pad_08[8];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct FrameCounter {
    unsigned int count;
} FrameCounter;

extern FrameCounter g_frameCount;
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, BasicKnockback *state);
extern void Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(
    KnockbackData *data, Moby *moby, float speed, float height, const VEC4 *position, const VEC4 *direction,
    Moby *attacker, unsigned char *phase, LaunchAnims anims);

static __inline__ Health *GetHealth(Moby *moby)
{
    Health *health = 0;

    if (moby->type->mobyClass->flags & 0x4000)
        health = moby->state;
    return health;
}

static __inline__ int HasFlag(unsigned int flag, unsigned int mask)
{
    return (flag & mask) != 0;
}

static __inline__ void StartKnockback(KnockbackData *data, Moby *moby, const float *speed, const float *height, const VEC4 *position,
                                      const VEC4 *direction, Moby *attacker, unsigned char *phase, LaunchAnims anims)
{
    Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(data, moby, *speed, *height, position, direction,
                                                                           attacker, phase, anims);
}

static __inline__ void Start(BasicKnockback *self, int strength, const VEC4 *position, const VEC4 *direction,
                             Moby *attacker)
{
    unsigned char *phase = &self->phase;

    if (self->config->anims.loop == self->config->anims.start
        && self->config->anims.loop == self->config->anims.end) {
        phase = 0;
        self->phase = 0xFF;
    }
    self->done = 0;
    SetActiveState__12StateMachineP5State(self->machine, self);
    StartKnockback(&self->data, self->machine->moby, &self->config->speeds[strength],
                   &self->config->heights[strength], position, direction, attacker, phase, self->config->anims);
}

int HandleDamage__14BasicKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    BasicKnockback *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction,
    Moby *attacker)
{
    Health *health = GetHealth(self->machine->moby);

    if (HasFlag(1 << type, self->config->typeMask) && HasFlag(1 << strength, self->config->strengthMask)) {
        float left = health->value - damage;

        if (left > self->config->minHealth) {
            health->value = left;
            if (g_frameCount.count - self->field_3C > self->config->minInterval)
                Start(self, strength, position, direction, attacker);
            return 2;
        }
        if (left <= 0.0f && self->deathState != 0) {
            health->value = left;
            Start(self, strength, position, direction, attacker);
            return 3;
        }
    }
    return -1;
}
