/* Arena3SentryGunMissile_Update__FP4Mobyf -- 1340 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the missile of the arena's sentry guns: up out of sight, a wait while the reticle marks
 * the target on the ground, then straight down onto it. While the missile falls, the retail code
 * works out the same colour four times, once for each of the four colours of the reticle.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float f0C;                              /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    u128 r0 = *(const u128 *)&src->left;
    u128 r1 = *(const u128 *)&src->up;
    u128 r2 = *(const u128 *)&src->forward;
    u128 r3 = *(const u128 *)&src->pos;

    *(u128 *)&dst->left = r0;
    *(u128 *)&dst->up = r1;
    *(u128 *)&dst->forward = r2;
    *(u128 *)&dst->pos = r3;
}

typedef struct MissileState {
    float targetX;                          /* 0x00 */
    float targetZ;                          /* 0x04 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    char reticle[0x38];                     /* 0x10 */
    unsigned int color[4];                  /* 0x48 */
    unsigned char quick;                    /* 0x58 */
} MissileState;

extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const float g_reticle_defaultNormalOffset;
extern float D_L14_003027C4[];
extern void Arena3SentryGunMissle_DrawTail__FP4Moby(Moby *self);
extern void Arena3SentryGunMissile_Detnonate__FP4Moby(Moby *self);

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *surface, const VEC3 *pos, float length, int a, int b);

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *distance, CollSurfaceInfo *surface, const VEC3 *pos, const VEC3 *dir, float length, int a,
    int b, int c, unsigned int d);

extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(void *reticle, const VEC3 *pos,
                                                          const VEC3 *normal, float offset,
                                                          unsigned int flags);

extern unsigned int COLOR_Lerp__FUiUif(unsigned int a, unsigned int b, float t);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void AddScaled3(VEC3 *out, const VEC3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ void CopyScaled3(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Negate3(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void ScaleBy3(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void SetReticleColor(MissileState *state, unsigned int color)
{
    state->color[0] = color;
    state->color[1] = color;
    state->color[2] = color;
    state->color[3] = color;
}

/* Drops the missile on its target and blows it up when it hits something. */
static __inline__ void Fall(Moby *self, MissileState *state)
{
    if (self->matrix.pos.y <= -5.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        CollSurfaceInfo surface;
        float distance;
        float speed = 40.0f * (1.0f / 50.0f);

        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &surface,
                POS(self), FORWARD(self), speed, 0x28, 0, 0, 0)) {
            Arena3SentryGunMissile_Detnonate__FP4Moby(self);
        } else {
            VEC3 pos;

            Arena3SentryGunMissle_DrawTail__FP4Moby(self);
            AddScaled3(POS(self), FORWARD(self), speed);
            pos.x = state->targetX;
            pos.z = state->targetZ;
            pos.y = 20.0f;
            if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                    &distance, &surface, &pos, 20.0f - D_L14_003027C4[0], 0x38, 0)) {
                float t;

                pos.y = 20.0f - distance + 0.1f;
                t = 1.0f - (self->matrix.pos.y - pos.y) / 20.0f;
                state->color[0] = COLOR_Lerp__FUiUif(0x7700FFFF, 0x770000FF, t);
                state->color[1] = COLOR_Lerp__FUiUif(0x7700FFFF, 0x770000FF, t);
                state->color[2] = COLOR_Lerp__FUiUif(0x7700FFFF, 0x770000FF, t);
                state->color[3] = COLOR_Lerp__FUiUif(0x7700FFFF, 0x770000FF, t);
                Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(state->reticle, &pos, &G_UpVector,
                    g_reticle_defaultNormalOffset, 0);
            }
        }
    }
}

void Arena3SentryGunMissile_Update__FP4Mobyf(Moby *self, float dt)
{
    MissileState *state = self->state;

    switch (self->phase) {
    case 0: {
        Arena3SentryGunMissle_DrawTail__FP4Moby(self);
        AddScaled3(POS(self), FORWARD(self), 40.0f * (1.0f / 50.0f));
        {
            VEC3 pos;
            CollSurfaceInfo surface;
            float distance;

            pos.x = state->targetX;
            pos.z = state->targetZ;
            pos.y = 20.0f;
            if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                    &distance, &surface, &pos, 20.0f - D_L14_003027C4[0], 0x38, 0)) {
                pos.y = 20.0f - distance + 0.1f;
                SetReticleColor(state, 0x7700FFFF);
                Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(state->reticle, &pos, &G_UpVector,
                    g_reticle_defaultNormalOffset, 0);
            }
        }
        if (self->matrix.pos.y >= 20.0f) {
            self->flags = self->flags | 0x20;
            {
                float wait = 4.0f;
                int quick = state->quick;

                self->phase = 1;
                if (quick)
                    wait = 1.0f;
                self->timer = wait;
            }
        }
        break;
    }
    case 1: {
        {
            VEC3 pos;
            CollSurfaceInfo surface;
            float distance;

            pos.x = state->targetX;
            pos.z = state->targetZ;
            pos.y = 20.0f;
            if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                    &distance, &surface, &pos, 20.0f - D_L14_003027C4[0], 0x38, 0)) {
                pos.y = 20.0f - distance + 0.1f;
                SetReticleColor(state, 0x7700FFFF);
                Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(state->reticle, &pos, &G_UpVector,
                    g_reticle_defaultNormalOffset, 0);
            }
        }
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            CopyScaled3(UP(self), &G_AtVector, 1.3f);
            Negate3(FORWARD(self), &G_UpVector);
            ScaleBy3(FORWARD(self), 1.3f);
            self->matrix.left.w = 0.0f;
            self->matrix.up.w = 0.0f;
            self->matrix.forward.w = 0.0f;
            self->matrix.pos.w = 1.0f;
            self->matrix.pos.x = state->targetX;
            self->matrix.pos.y = 20.0f;
            self->matrix.pos.z = state->targetZ;
            self->flags = (int)self->flags & ~0x20;
            self->phase = 2;
        }
        break;
    }
    case 2: {
        Fall(self, state);
        break;
    }
    }
}
