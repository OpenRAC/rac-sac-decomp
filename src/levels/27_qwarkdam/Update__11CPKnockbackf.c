/* Update__11CPKnockbackf -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the pirate along its knockback. Once that has ended the pirate falls on,
 * and it is removed when it is far enough below the dam.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct LaunchAnims {
    unsigned char anim[4];          /* 0x00 */
} LaunchAnims;

typedef struct KnockbackConfig {
    int unk_00;                     /* 0x00 */
} KnockbackConfig;

typedef struct BasicKnockbackConfig {
    LaunchAnims anims;              /* 0x00 */
    char pad_04[8];
    KnockbackConfig knockback;      /* 0x0C */
} BasicKnockbackConfig;

typedef struct KnockbackData {
    VEC4 velocity;                  /* 0x00 */
    char pad_10[0x10];
} KnockbackData;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
    const BasicKnockbackConfig *config; /* 0x0C */
    KnockbackData data;             /* 0x10 */
    char restrictData[0x14];        /* 0x30 */
    unsigned char landed;           /* 0x44 */
} State;

extern int Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(
    KnockbackData *data, const KnockbackConfig *config, Moby *moby, void *restrictData,
    unsigned char *flags, LaunchAnims anims);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

typedef struct Result {
    unsigned char value;
} Result;

static __inline__ Result NearlyEqual(float a, float b, float epsilon)
{
    Result result;

    result.value = __builtin_fabsf(a - b) <= epsilon;
    return result;
}

static __inline__ int UpdateData(State *self, const BasicKnockbackConfig *config, Moby *moby)
{
    LaunchAnims anims = config->anims;

    return Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(&self->data,
        &config->knockback, moby, self->restrictData, 0, anims);
}

void Update__11CPKnockbackf(State *self, float dt)
{
    if (UpdateData(self, self->config, self->machine->owner)) {
        Moby *moby = self->machine->owner;

        if (NearlyEqual(moby->pos.y, 5.0f, 0.1f).value)
            self->landed = 1;
        else
            moby->pos.y += self->data.velocity.y;
    }
    if (self->machine->owner->pos.y <= -12.0f)
        MOBY_DestroyMoby__FP4MobybN21(self->machine->owner, 1, 1, 1);
}
