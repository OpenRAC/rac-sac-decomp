/* DroneShot_Update__FP4Mobyf -- 1208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies a drone's shot forward with its trail of particles. The shot damages the
 * moby it hits, bursts into sparks there, and disappears after five seconds.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

struct Moby;

typedef int (*DamageFunc)(struct Moby *moby, float damage, int type, int strength, const VEC4 *pos,
                          const VEC4 *direction, struct Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;          /* 0x20 */
} MobyType;

typedef struct TrailParticle {
    char pad_00[0xC];
    VEC3 pos;                   /* 0x0C */
} TrailParticle;

typedef struct DroneShotState {
    int unk_00[3];              /* 0x00 */
    TrailParticle *trail[5];    /* 0x0C */
} DroneShotState;

typedef struct DroneShotParams {
    int unk_00;                 /* 0x00 */
    struct Moby *parent;        /* 0x04 */
    int unk_08;                 /* 0x08 */
    float distance;             /* 0x0C */
    int unk_10;                 /* 0x10 */
    float speed;                /* 0x14 */
} DroneShotParams;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x10];
    DroneShotParams *params;    /* 0x54 */
    DroneShotState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    int unk_00[4];              /* 0x00 */
    Moby *moby;                 /* 0x10 */
    int kind;                   /* 0x14 */
    int unk_18[2];              /* 0x18 */
} CollSurfaceInfo;

extern int G_levelId;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a,
    int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b,
                                                  unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b,
                                              unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b,
                                                  unsigned int level, int replay);
extern void SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(
    int kind, const VEC4 *pos, const VEC4 *velocity, float size, float startScale, float endScale,
    unsigned int startColor, unsigned int endColor, float drag, float life, int fade, float spin,
    int flag, int force);
extern int func_L16_0E2870(Moby *self);

#define ATTACKER_ID 0x19DFD3D4
#define ATTACK_ID 0xD9A0B1B8

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void ScaleBy(VEC4 *out, float scale, const VEC4 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void RandomDirection(VEC4 *out)
{
    float angle;
    float cosine;
    float sine;
    float ring;

    out->z = rand() * (1.0f / 1073741824.0f) - 1.0f;
    angle = rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

void DroneShot_Update__FP4Mobyf(Moby *self, float dt)
{
    DroneShotParams *params = self->params;
    DroneShotState *state = self->state;
    float hit;
    CollSurfaceInfo info;
    int stopped;

    if (!(self->flags & 1))
        return;
    self->timer += dt;
    if (self->timer >= 5.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    stopped = 0;
    if ((unsigned char)MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
            &hit, &info, (const VEC3 *)&self->pos, (const VEC3 *)&self->forward, params->speed * dt, 0x28, 0,
            0, 0, 0)) {
        if (info.kind == 2) {
            if (info.moby != params->parent) {
                MobyType *type = info.moby->type;

                if (type->damage != 0) {
                    float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(
                        ATTACKER_ID, ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                    int kind = ENEMYSTATS_GetAttackType__FUiUiUib(
                        ATTACKER_ID, ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                    int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(
                        ATTACKER_ID, ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                    type->damage(info.moby, damage, kind, strength, &self->pos, &self->forward, self);
                }
                stopped = 1;
            }
        } else {
            stopped = 1;
        }
        if (stopped) {
            VEC4 pos;
            VEC4 velocity;

            Copy4(&pos, &self->pos);
            RandomDirection(&velocity);
            SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(0, &pos, &velocity, 0.1f, 0.5f, 0.03f,
                                                           0xFF0000FF, 0x00FFFFFF, 0.001f, 1.0f, 0,
                                                           1.0f, 3, 0);
            func_L16_0E2870(self);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }

    if (!stopped) {
        VEC4 move;
        VEC4 pos;
        VEC4 step;
        unsigned int i;

        ScaleBy(&move, params->speed * dt, &self->forward);
        Add(&self->pos, &self->pos, &move);
        params->distance += params->speed * dt;
        func_L16_0E2870(self);
        Scale(&pos, &self->forward, -0.375f);
        Add(&pos, &self->pos, &pos);
        Scale(&step, &self->forward, 0.15f);
        for (i = 0; i < 5; i++) {
            Copy(&state->trail[i]->pos, &pos);
            Add(&pos, &pos, &step);
        }
    }
}
