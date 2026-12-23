/* IsValid__14BasicKnockback -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the knockback is the running state and either still moving or
 * within its recovery time.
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

extern unsigned int g_frameCount;

int IsValid__14BasicKnockback(BasicKnockback *self)
{
    int valid = 0;

    if (self->machine->current == self
        && (!self->done || g_frameCount - self->lastFrame < self->config->recoverTime))
        valid = 1;
    return valid;
}
