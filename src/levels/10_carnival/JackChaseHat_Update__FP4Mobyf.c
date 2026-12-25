/* JackChaseHat_Update__FP4Mobyf -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies the thrown hat: it speeds up to its top speed and moves along its way. When the distance to
 * its aim is used up it hits the target, throws sparks from it and disappears; until then it draws
 * its trail.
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

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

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

typedef struct MATRIX3 { VEC3 left, up, forward; } MATRIX3;
typedef struct RIBBON_LinearGroup { int data[7]; } RIBBON_LinearGroup;

typedef struct RIBBON_LinearPoint {
    VEC3 pos;                               /* 0x00 */
    VEC3 side;                              /* 0x0C */
    float alpha;                            /* 0x18 */
    float time;                             /* 0x1C */
} RIBBON_LinearPoint;

typedef struct SPARK_WedgeEmitter {
    MATRIX3 matrix;                         /* 0x00 */
    VEC3 pos;                               /* 0x24 */
    float f30;                              /* 0x30 */
    float f34;                              /* 0x34 */
    float f38;                              /* 0x38 */
    float f3C;                              /* 0x3C */
    float ground;                           /* 0x40 */
    float f44;                              /* 0x44 */
    const void *config;                     /* 0x48 */
} SPARK_WedgeEmitter;

typedef struct HatTypeCallbacks {
    char pad_00[0x10];
    int (*damage)(Moby *moby, float damage, int type, int strength, const VEC3 *from, const VEC4 *to, Moby *attacker);
} HatTypeCallbacks;

typedef struct HatState {
    RIBBON_LinearGroup trail;               /* 0x00 */
    Moby *target;                           /* 0x1C */
    Moby *owner;                            /* 0x20 */
    VEC3 dir;                               /* 0x24 */
    float field_30;                         /* 0x30 */
    float distance;                         /* 0x34 */
    float speed;                            /* 0x38 */
} HatState;

extern int D_L10_0026E0C0;
extern const char D_L10_002AEA18[];
extern void DEBUGDRAW_DrawPoint__FPC4VEC4fUi(const VEC4 *pos, float size, u32 color);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *emitter, int count, float time, float step);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(RIBBON_LinearGroup *group, const RIBBON_LinearPoint *point, float step, int restart);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

/* Hits the target and throws sparks from it. */
static __inline__ void HitTarget(Moby *self, HatState *state)
{
    VEC4 to;
    SPARK_WedgeEmitter emitter;
    SPARK_WedgeEmitter *e;

    SetPoint(&to, &state->dir);
    ((HatTypeCallbacks *)((void **)state->target->type)[4])->damage(state->target, 3.0f, 1, 2, POS(self), &to, self);
    e = &emitter;
    e->config = D_L10_002AEA18;
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&e->matrix, &self->matrix);
    Copy3(&emitter.pos, POS(self));
    emitter.f38 = 0.52359879f;emitter.f3C = 0.52359879f;emitter.f34 = 0.5f;emitter.f30 = 0.0f;emitter.f44 = 1.0f;
    emitter.ground = state->owner != 0 ? state->owner->matrix.pos.y : 0.0f;
    EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L10_0026E0C0, e, 30, 0.0f, 0.0f);
}

static __inline__ void DrawTrail(const Moby *self, HatState *state)
{
    RIBBON_LinearPoint point;

    Copy3(&point.pos, POS(self));
    point.alpha = 1.0f;
    point.time = 0.0f;
    Copy3(&point.side, LEFT(self));
    RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(&state->trail, &point, 0.1f, 0);
}

void JackChaseHat_Update__FP4Mobyf(Moby *self, float dt)
{
    HatState *state = self->state;

    state->speed += 0.07f;
    if (state->speed > 0.6f)
        state->speed = 0.6f;
    state->distance -= state->speed;
    AddScaled(POS(self), POS(self), &state->dir, state->speed);
    DEBUGDRAW_DrawPoint__FPC4VEC4fUi(&state->target->matrix.pos, 0.5f, 0xFFFF00FF);
    if (state->distance <= 0.0f) {
        HitTarget(self, state);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        DrawTrail(self, state);
    }
}
