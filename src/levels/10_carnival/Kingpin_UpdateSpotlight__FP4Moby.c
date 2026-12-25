/* Kingpin_UpdateSpotlight__FP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the kingpin's spotlight along his view: creates the light the first time, then moves it,
 * and enters its cone, as wide as the light's angle makes it, in the list of hot spots.
 */

typedef unsigned int u32;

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

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct Spotlight Spotlight;

typedef struct SpotlightParams {
    int f00;                                /* 0x00 */
    int f04;                                /* 0x04 */
    int f08;                                /* 0x08 */
    u32 color;                              /* 0x0C */
} SpotlightParams;

typedef struct MATRIX43 {
    VEC3 left;                              /* 0x00 */
    VEC3 up;                                /* 0x0C */
    VEC3 forward;                           /* 0x18 */
    VEC3 pos;                               /* 0x24 */
} MATRIX43;

typedef struct KingpinState {
    char pad_00[0xA4];
    Spotlight *light;                       /* 0xA4 */
    VEC3 lightPos;                          /* 0xA8 */
    VEC3 lightDir;                          /* 0xB4 */
    char pad_C0[4];
    unsigned char lightOn;                  /* 0xC4 */
    SpotlightParams params;                 /* 0xC8 */
} KingpinState;

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern Spotlight *Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(const MATRIX43 *matrix, const SpotlightParams *params);
extern void Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(Spotlight *light, const MATRIX43 *matrix);
extern float Spotlight_GetLength__FP9Spotlight(Spotlight *light);
extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int kind, float radius, const MATRIX43 *matrix, u32 color, u32 a, float length, int b, int c, int d);

static __inline__ float Wave(float x)
{
    float k = 0.225f;

    x += k * (x * EeAbs(x) - x);
    return x;
}

static __inline__ float FastSin(float a)
{
    return Wave(EeAbs(a) * -0.24757436f + 0.7777778f);
}

static __inline__ float FastCos(float a)
{
    return Wave(EeAbs(a) * -0.88419408f + 2.7777777f);
}

static __inline__ float FastTan(float a, float b)
{
    float c = FastCos(a);

    if (c == 0.0f)
        return 0.0f;
    return FastSin(b) / c;
}

void Kingpin_UpdateSpotlight__FP4Moby(Moby *self)
{
    KingpinState *state = self->state;
    MATRIX43 matrix;

    Copy3(&matrix.pos, &state->lightPos);
    Copy3(&matrix.forward, &state->lightDir);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&matrix.left, &matrix.up, &matrix.forward);
    if (state->light == 0) {
        state->light = Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(&matrix, &state->params);
    } else {
        float tangent;

        Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(state->light, &matrix);
        tangent = FastTan(2.1816616f, 0.6108653f);
        SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(
            32, tangent * Spotlight_GetLength__FP9Spotlight(state->light), &matrix, state->params.color, 0,
            Spotlight_GetLength__FP9Spotlight(state->light), 0, 0, 1);
    }
    state->lightOn = 1;
}
