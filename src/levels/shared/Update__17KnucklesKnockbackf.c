/* Update__17KnucklesKnockbackf -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the enemy along its knockback or launch, breaks what it runs into and
 * destroys it once a deadly flight has ended.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct LaunchAnims {
    unsigned char start; /* 0x00 */
    unsigned char loop; /* 0x01 */
    unsigned char land; /* 0x02 */
    unsigned char blend; /* 0x03, in hundredths of a second */
} LaunchAnims;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct KnockbackConfig {
    float radius; /* 0x00 */
    char pad_04[0xC];
} KnockbackConfig;

typedef struct KnockbackSettings {
    LaunchAnims anims[2]; /* 0x00, normal and deadly hit */
    KnockbackConfig config; /* 0x08 */
    const float *speeds; /* 0x18 */
    const float *heights; /* 0x1C */
    unsigned char slideOnKill; /* 0x20 */
} KnockbackSettings;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct KnockbackVtbl {
    char pad_00[0x78];
    short destroyDelta; /* 0x78 */
    short destroyIndex; /* 0x7A */
    void (*destroyMoby)(void *self); /* 0x7C */
} KnockbackVtbl;

typedef struct KnucklesKnockback {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
    const KnockbackVtbl *vtbl; /* 0x08 */
    const KnockbackSettings *settings; /* 0x0C */
    char motion[0x20]; /* 0x10 */
    char transient[0x8]; /* 0x30 */
    unsigned char finished; /* 0x38 */
    unsigned char killed; /* 0x39 */
    unsigned char animPhase; /* 0x3A */
} KnucklesKnockback;

struct KnockbackData;
struct Launch;

extern int Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(
    struct KnockbackData *data, const KnockbackConfig *config, Moby *moby, void *transient, unsigned char *phase,
    LaunchAnims anims);
extern int Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(
    struct Launch *launch, Moby *moby, float radius, unsigned char *phase, LaunchAnims anims);
extern int Launch_Update__FP6LaunchP7MATRIX4f(struct Launch *launch, MATRIX4 *matrix, float radius);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);

void Update__17KnucklesKnockbackf(KnucklesKnockback *self, float deltaTime)
{
    Moby *moby = self->machine->moby;
    const LaunchAnims *anims = self->killed ? &self->settings->anims[1] : &self->settings->anims[0];
    const KnockbackSettings *settings = self->settings;
    unsigned char *phase = self->animPhase != 0xFF ? &self->animPhase : 0;

    if (!self->killed || settings->slideOnKill) {
        LaunchAnims current = *anims;

        self->finished = Knockback_Update__FP13KnockbackDataPC15KnockbackConfigP4MobyPvPUcG11LaunchAnims(
            (struct KnockbackData *)self->motion, &settings->config, moby, self->transient, phase, current);
    } else {
        struct Launch *launch = (struct Launch *)self->motion;

        if (phase != 0) {
            LaunchAnims current = *anims;

            self->finished = Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(launch, moby, settings->config.radius,
                                                                                  phase, current);
        } else {
            self->finished = Launch_Update__FP6LaunchP7MATRIX4f(launch, &moby->matrix, settings->config.radius);
        }
    }
    GU_DamageBreakables__FPC4VEC3fUi((const VEC3 *)&moby->matrix.pos, self->settings->config.radius, 0);
    if (self->finished && self->killed) {
        self->vtbl->destroyMoby((char *)self + self->vtbl->destroyDelta);
    }
}
