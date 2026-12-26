/* FirePlace_Update__FP4Mobyf -- 1284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives off three clouds of fire particles at steady rates, with particles scaled by the size of the
 * fireplace: one that stays at the fire, one that rises from just above it and one that sinks from
 * just below it. Scrolls the three pairs of texture edges that its six cards share, and registers
 * the drawing of the cards once per frame.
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

typedef struct DUST_Config {
    float f00;                              /* 0x00 */
    float f04;                              /* 0x04 */
    float f08;                              /* 0x08 */
    float f0C;                              /* 0x0C */
    float f10[4];                           /* 0x10 */
    float f20;                              /* 0x20 */
    float f24[5];                           /* 0x24 */
} DUST_Config;

typedef struct DUST_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float f0C;                              /* 0x0C */
    float f10;                              /* 0x10 */
    float f14;                              /* 0x14 */
    float scale;                            /* 0x18 */
    const DUST_Config *config;              /* 0x1C */
} DUST_SphereEmitter;

typedef struct FirePlaceParams {
    float scale;                            /* 0x00 */
    unsigned char hidden;                   /* 0x04 */
} FirePlaceParams;

typedef struct FirePlaceState {
    float emitted[3];                       /* 0x00 */
    float left[3];                          /* 0x0C */
    float right[3];                         /* 0x18 */
} FirePlaceState;

typedef struct DRAW_RenderContext DRAW_RenderContext;
extern int D_L07_0025B1F8;
extern unsigned char D_L07_0025B20C;
extern u32 g_FirePlace_smokeMat1;
extern const DUST_Config D_L07_002992B8;
extern const DUST_Config D_L07_002992F0;
extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float time, float timeStep);
extern void FirePlace_CardPreRender__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void *callback, void *data, u32 material);

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitSteadily(int system, const DUST_SphereEmitter *emitter, float *emitted, float rate)
{
    float timeStep = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *emitted;
    float due = before + rate;
    float whole = floorf(due);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - before) * timeStep, timeStep);
        *emitted = due - whole;
    } else {
        *emitted = due;
    }
}

static __inline__ void AddScaled3(VEC3 *v, const VEC3 *d, float s)
{
    v->x += s * d->x; v->y += s * d->y; v->z += s * d->z;
}

void FirePlace_Update__FP4Mobyf(Moby *self, float dt)
{
    FirePlaceParams *params = self->params;
    FirePlaceState *state = self->state;
    DUST_SphereEmitter emitter;
    DUST_Config stillConfig;
    DUST_Config movingConfig;

    Copy3(&emitter.center, POS(self));
    emitter.f0C = 0.0f;
    emitter.f10 = 0.0f;
    emitter.f14 = -1.0f;
    emitter.scale = 1.0f;
    stillConfig = D_L07_002992B8;
    stillConfig.f0C *= params->scale;
    stillConfig.f08 *= params->scale;
    stillConfig.f04 *= params->scale;
    stillConfig.f00 *= params->scale;
    emitter.config = &stillConfig;
    EmitSteadily(D_L07_0025B1F8, &emitter, &state->emitted[0], 0.5f);

    movingConfig = D_L07_002992F0;
    movingConfig.f0C *= params->scale;
    movingConfig.f08 *= params->scale;
    movingConfig.f04 *= params->scale;
    movingConfig.f00 *= params->scale;
    AddScaled3(&emitter.center, UP(self), 0.1f);
    emitter.config = &movingConfig;
    EmitSteadily(D_L07_0025B1F8, &emitter, &state->emitted[1], 0.5f);

    AddScaled3(&emitter.center, UP(self), -0.2f);
    movingConfig.f20 = -movingConfig.f20;
    EmitSteadily(D_L07_0025B1F8, &emitter, &state->emitted[2], 0.25f);

    state->left[0] += 0.004f;
    state->right[0] += 0.004f;
    state->left[1] += 0.004f * 1.27f;
    state->right[1] += 0.004f * 1.27f;
    state->left[2] += 0.004f * 0.61f;
    state->right[2] += 0.004f * 0.61f;
    if (state->left[0] > 1.0f) {
        state->left[0] = 0.0f;
        state->right[0] = 1.0f;
    }
    if (state->left[1] > 1.0f) {
        state->left[1] = 0.0f;
        state->right[1] = 1.0f;
    }
    if (state->left[2] > 1.0f) {
        state->left[2] = 0.0f;
        state->right[2] = 1.0f;
    }
    if (D_L07_0025B20C) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            FirePlace_CardPreRender__FPC18DRAW_RenderContextPv, self->type, g_FirePlace_smokeMat1);
        D_L07_0025B20C = 0;
    }
}
