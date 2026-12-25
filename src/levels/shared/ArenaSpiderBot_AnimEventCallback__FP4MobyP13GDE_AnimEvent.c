/* ArenaSpiderBot_AnimEventCallback__FP4MobyP13GDE_AnimEvent -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles an animation event of the spider bot: a footstep event looks for the
 * ground below the foot, plays the footstep sound and emits sparks or dust
 * depending on the surface; every event goes on to the common arena handler.
 *
 * The w components of the three axes are stored but never read, since only the
 * 3x3 part of the basis is used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;


typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SpiderBotState {
    char pad_00[0x50];
    VEC3 feet[4];                   /* 0x50 */
    unsigned char feetValid;        /* 0x80 */
} SpiderBotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x4];
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    SpiderBotState *state;          /* 0x58 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    int type;                       /* 0x24 */
    int foot;                       /* 0x28 */
} GDE_AnimEvent;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[0x2];
    unsigned short type;            /* 0x0E */
    char pad_10[0x10];
} CollSurfaceInfo;

typedef struct CollisionSurfaceTypeDef {
    unsigned int id;                /* 0x00 */
    char pad_04[0xC];
} CollisionSurfaceTypeDef;

typedef struct FootstepSounds {
    char data[0x240];
} FootstepSounds;

struct STREAK_Config;
struct DUST_Config;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0, radius1;         /* 0x0C */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const struct STREAK_Config *config; /* 0x24 */
} STREAK_ConeEmitter;

typedef struct DUST_ConeEmitter {
    MATRIX3 basis;                  /* 0x00 */
    VEC3 center;                    /* 0x24 */
    float minCosine;                /* 0x30 */
    float radius0, radius1;         /* 0x34 */
    const struct DUST_Config *config;   /* 0x3C */
    VEC3 velocity;                  /* 0x40 */
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

extern const FootstepSounds D_L03_003D7730[];
extern float D_L03_00302A44;
extern const CollisionSurfaceTypeDef *G_collisionSurfaceTypeDefs;
extern const VEC3 G_UpVector;
extern unsigned int D_L03_00295108;
extern unsigned int D_L03_0029510C;
extern unsigned int D_L03_00295110;
extern int D_L03_00295100;
extern int D_L03_00295104;
extern const struct STREAK_Config D_L03_002D5F20;
extern const struct DUST_Config D_L03_002D5F50;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *surface, const VEC3 *from, float bottom, int mask, int flags);
extern void Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(Moby *self, const GDE_AnimEvent *event, const FootstepSounds *sounds, const CollSurfaceInfo *surface);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int count, float age, float step);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float age, float step);
extern int Arena_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSq);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Builds the three axes around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC4 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Looks for the ground a short way below a point. */
static __inline__ int FindGround(float *height, CollSurfaceInfo *surface, const VEC3 *from)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(height, surface, from, from->y - D_L03_00302A44, 0x78, 0);
}

int ArenaSpiderBot_AnimEventCallback__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    if (event->type == 0x5F660CB5) {
        SpiderBotState *state = self->state;
        CollSurfaceInfo surface;
        float height;
        int foot;
        unsigned char hit;

        if (!state->feetValid)
            return 1;
        foot = event->foot;
        hit = FindGround(&height, &surface, &state->feet[foot]);
        if (hit) {
            unsigned int type;

            Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(self, event, &D_L03_003D7730[self->form], &surface);
            type = G_collisionSurfaceTypeDefs[surface.type].id;
            if (type == D_L03_00295108 || type == D_L03_0029510C) {
                STREAK_ConeEmitter sparks;

                Copy3(&sparks.center, &state->feet[foot]);
                Copy3(&sparks.axis, &G_UpVector);
                sparks.radius0 = 0.01f;
                sparks.radius1 = 0.01f;
                sparks.minCosine = 0.0f;
                sparks.config = &D_L03_002D5F20;
                EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00295100, &sparks, 3, 0.0f, 0.0f);
            } else if (type == D_L03_00295110) {
                DUST_ConeEmitter dust;
                MATRIX4 basis;

                Set3(&dust.velocity, 0.0f, 0.0f, 0.0f);
                Copy3(&dust.center, &state->feet[event->foot]);
                BuildBasis(&basis, &self->matrix.up, &self->matrix.right);
                VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&dust.basis, &basis);
                dust.minCosine = 0.65f;
                dust.radius0 = 0.0f;
                dust.radius1 = 0.02f;
                dust.config = &D_L03_002D5F50;
                dust.parent = 0;
                EmitParticles__FiPC16DUST_ConeEmitteriff(D_L03_00295104, &dust, 15, 0.0f, 0.0f);
            }
        }
    }
    return Arena_AnimEventCB__FP4MobyP13GDE_AnimEvent(self, event);
}
