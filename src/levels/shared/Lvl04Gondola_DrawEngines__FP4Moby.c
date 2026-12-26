/* Lvl04Gondola_DrawEngines__FP4Moby -- 992 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the engines of a gondola: builds upright axes from the way it faces, moves the jet of each
 * engine along with it and draws its flare. One kind of engine always runs, the others only while
 * the gondola still has enough health.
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

extern float sqrtf(float x);

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSq3(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

typedef struct FLARE_ClusterConfig {
    float baseSize;                         /* 0x00 */
} FLARE_ClusterConfig;

typedef struct JET_Effect {
    char flares[0x30];                      /* 0x00 */
    VEC3 previousPos;                       /* 0x30 */
    VEC3 previousDirection;                 /* 0x3C */
    VEC3 pos;                               /* 0x48 */
    VEC3 direction;                         /* 0x54 */
    char pad_60[8];
} JET_Effect;

typedef struct JET_EffectConfig {
    int field_00;                           /* 0x00 */
    u32 texture;                            /* 0x04 */
    float minSize;                          /* 0x08 */
    float sizeRange;                        /* 0x0C */
    FLARE_ClusterConfig flares;             /* 0x10 */
    char pad_14[0x18C];
} JET_EffectConfig;

typedef struct GondolaState {
    char pad_00[0x28];
    float maxHealth;                        /* 0x28 */
    float health;                           /* 0x2C */
    char pad_30[0x21];
    unsigned char enginesOn;                /* 0x51 */
    char pad_52[0xE];
    JET_Effect jets[7];                     /* 0x60 */
} GondolaState;

extern const VEC3 G_UpVector;
extern const VEC3 D_L10_002AEE68[7];
extern const u32 D_L10_002AEEC0[7];
extern JET_EffectConfig D_L10_003B2578[];
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *effect, const JET_EffectConfig *config,
    float power);

struct DRAW_VertexUVColorPosF;
extern struct DRAW_VertexUVColorPosF *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(void *vertices,
    const void *cluster, const FLARE_ClusterConfig *config, int count, float size, const VEC3 *left, const VEC3 *up,
    const VEC3 *forward, const VEC3 *pos, u32 texture);

/* Copies a matrix one number at a time. */
static __inline__ void CopyAxes(MATRIX4 *out, const MATRIX4 *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->left.x = m->left.x;
    out->left.y = m->left.y;
    out->left.z = m->left.z;
    out->left.w = m->left.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

static __inline__ void Negate3(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Normalize3(VEC3 *v)
{
    float lengthSq = LengthSq3(v);
    float inverse;

    if (lengthSq < 9.5367431640625e-07f)
        return;
    inverse = 1.0f / sqrtf(lengthSq);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

/* Makes the side and up axes of a matrix fit its forward axis. */
static __inline__ void SetUpright(MATRIX4 *m, const VEC3 *up)
{
    Cross3((VEC3 *)&m->left, up, (const VEC3 *)&m->forward);
    m->left.w = 0.0f;
    Normalize3((VEC3 *)&m->left);
    Cross3((VEC3 *)&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->left);
    m->up.w = 0.0f;
}

/* Moves a jet and remembers where it was before. */
static __inline__ void MoveJet(JET_Effect *effect, const JET_EffectConfig *config, const VEC3 *pos,
    const VEC3 *direction, float power)
{
    Copy3(&effect->previousPos, &effect->pos);
    Copy3(&effect->previousDirection, &effect->direction);
    Copy3(&effect->pos, pos);
    Copy3(&effect->direction, direction);
    JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(effect, config, power);
}

static __inline__ void DrawJet(const JET_Effect *effect, const JET_EffectConfig *config, const MATRIX4 *m, float power)
{
    FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(0, effect->flares,
        &config->flares, 2, config->minSize + config->sizeRange * power, (const VEC3 *)&m->left, (const VEC3 *)&m->up,
        (const VEC3 *)&m->forward, &effect->pos, config->texture);
}

void Lvl04Gondola_DrawEngines__FP4Moby(Moby *self)
{
    GondolaState *state = self->state;
    MATRIX4 axes;
    unsigned int i;

    if (!(self->flags & 0x200) || !state->enginesOn)
        return;
    CopyAxes(&axes, &self->matrix);
    Negate3((VEC3 *)&axes.forward, (const VEC3 *)&axes.forward);
    SetUpright(&axes, &G_UpVector);
    for (i = 0; i < 7; i++) {
        JET_Effect *jet;
        const JET_EffectConfig *config;
        u32 mainKind = 1;
        u32 kind = D_L10_002AEEC0[i];

        if (kind == mainKind || state->health >= state->maxHealth * 0.9f) {
            float power = 0.75f;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&axes.pos, &self->matrix, &D_L10_002AEE68[i]);
            axes.pos.w = 1.0f;

            jet = &state->jets[i];
            config = &D_L10_003B2578[kind];
            MoveJet(jet, config, (const VEC3 *)&axes.pos, (const VEC3 *)&axes.forward, power);
            DrawJet(jet, config, &axes, power);
        }
    }
}
