/* Spitfire_Update__FP4Mobyf -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the spitfire along its direction, throws the three spinning whips around
 * it, and detonates it when it hits something or its time runs out. The sign of
 * the constant turning angle is tested on every pass of the loop, as in the retail.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Moby;

typedef struct SoundHandle {
    unsigned char c[8];
} SoundHandle;

/* Settings shared by the shots of one emitter. */
typedef struct Spitfire_EmitterConfig {
    char pad_00[0x38];
    unsigned int soundBank;         /* 0x38 */
    unsigned int launchSoundId;     /* 0x3C */
    unsigned int loopSoundId;       /* 0x40 */
    unsigned int blastSoundId;      /* 0x44 */
    int blastEffect;                /* 0x48 */
    SoundHandle loopSound;          /* 0x4C */
    SoundHandle launchSound;        /* 0x54 */
    SoundHandle blastSound;         /* 0x5C */
} Spitfire_EmitterConfig;

typedef struct PLAYER {
    char pad_00[0x260];
    struct Moby *moby;              /* 0x260 */
} PLAYER;

typedef struct SpitfireState {
    PLAYER *owner;                  /* 0x00 */
    VEC3 dir;                       /* 0x04 */
    float damage;                   /* 0x10 */
    VEC3 side;                      /* 0x14 */
    float speed;                    /* 0x20 */
    int damageId;                   /* 0x24 */
    int soundHandle;                /* 0x28 */
    const Spitfire_EmitterConfig *config;   /* 0x2C */
} SpitfireState;

typedef int (*HitFn)(struct Moby *self, float damage, int type, int strength, const VEC3 *pos,
                     const VEC3 *dir, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float height;                   /* 0x3C */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    SpitfireState *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int unk_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

extern int D_L01_0026CA80;
extern float cosf(float x);
extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info,
    const VEC3 *origin, const VEC3 *dir, float length, int a, int b, int c, unsigned int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine, float cosine);
extern void Spitfire_Detonate__FP4Moby(Moby *self);
extern void Spitfire_EmitSpinWhip__FiPC22Spitfire_EmitterConfigPC4VEC3T2P4VEC3f(int system,
    const Spitfire_EmitterConfig *config, const VEC3 *pos, const VEC3 *axis, VEC3 *side, float damage);
extern int Spitfire_ProxMobyColl__FP4Moby(Moby *self);
extern int Spitfire_Collision__FP4Moby(Moby *self);

static __inline__ int HitMoby(const CollSurfaceInfo *info)
{
    return info->type == 2;
}

static __inline__ float SinFromCos(const float *angle, float cosine)
{
    float turn = *angle;
    float sine = sqrtf(1.0f - cosine * cosine);

    if (turn < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

static __inline__ int IsBlocked(const CollSurfaceInfo *info, const SpitfireState *state)
{
    unsigned char blocked = 0;

    if (!HitMoby(info) || info->moby != state->owner->moby) {
        blocked = 1;
    }
    return blocked;
}

void Spitfire_Update__FP4Mobyf(Moby *self, float dt)
{
    SpitfireState *state = self->state;
    CollSurfaceInfo info;
    float distance;
    unsigned int i;

    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &self->pos, &state->dir,
            state->speed, 0x28, 0, 0, 0)) {
        unsigned char blocked = IsBlocked(&info, state);

        if (blocked) {
            Spitfire_Detonate__FP4Moby(self);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }
    AddScaled(&self->pos, &state->dir, state->speed);
    {
        float angle = 2.0943952f;

        for (i = 0; i < 3; i++) {
            float cosine;

            Spitfire_EmitSpinWhip__FiPC22Spitfire_EmitterConfigPC4VEC3T2P4VEC3f(D_L01_0026CA80, state->config, &self->pos,
                (const VEC3 *)&self->up, &state->side, state->damage);
            cosine = cosf(angle);
            RotateVec3__FP4VEC3PC4VEC3T1ff(&state->side, &state->side, (const VEC3 *)&self->up, SinFromCos(&angle, cosine), cosine);
        }
    }
    if (Spitfire_ProxMobyColl__FP4Moby(self)) {
        if (self->timer > 5.0f) {
            self->timer = 5.0f;
        }
    }
    self->timer -= 1.0f;
    if (self->timer <= 0.0f || Spitfire_Collision__FP4Moby(self)) {
        Spitfire_Detonate__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
