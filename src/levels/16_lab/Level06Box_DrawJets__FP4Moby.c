/* Level06Box_DrawJets__FP4Moby -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the four jets under a box along with it and draws the flare of each.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Level06Box_Init__FP4Moby.c.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct FLARE_Cluster {
    char pad_00[0x30];
} FLARE_Cluster;

typedef struct FLARE_ClusterConfig {
    float baseSize;                 /* 0x00 */
} FLARE_ClusterConfig;

typedef struct JET_Effect {
    FLARE_Cluster flares;           /* 0x00 */
    VEC3 previousPos;               /* 0x30 */
    VEC3 previousDirection;         /* 0x3C */
    VEC3 pos;                       /* 0x48 */
    VEC3 direction;                 /* 0x54 */
    char pad_60[8];
} JET_Effect;

typedef struct JET_EffectConfig {
    int field_00;                   /* 0x00 */
    unsigned int texture;           /* 0x04 */
    float minSize;                  /* 0x08 */
    float sizeRange;                /* 0x0C */
    FLARE_ClusterConfig flares;     /* 0x10 */
} JET_EffectConfig;

typedef struct BoxState {
    char pad_000[0x18];
    JET_Effect jets[4];             /* 0x018 */
    VEC3 velocity;                  /* 0x1B8 */
    unsigned int sound;             /* 0x1C4 */
    unsigned char size;             /* 0x1C8 */
    unsigned char field_1C9;        /* 0x1C9 */
    char pad_1CA[2];
    float height;                   /* 0x1CC */
} BoxState;

struct DRAW_VertexUVColorPosF;

extern const VEC3 D_L16_002B9660[][4];      /* the places of the four jets, for each size of box */
extern JET_EffectConfig D_L16_003BC868;

extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *effect, const JET_EffectConfig *config,
                                                                 float power);
extern struct DRAW_VertexUVColorPosF *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    struct DRAW_VertexUVColorPosF *vertices, const FLARE_Cluster *cluster, const FLARE_ClusterConfig *config,
    int count, float size, const VEC3 *right, const VEC3 *forward, const VEC3 *up, const VEC3 *pos,
    unsigned int texture);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void Negate(VEC3 *dst, const VEC3 *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

/* Adds a vector times a factor. */
static __inline__ void AddScaled(VEC3 *dst, const VEC3 *a, const VEC3 *b, float scale)
{
    dst->x = a->x + b->x * scale;
    dst->y = a->y + b->y * scale;
    dst->z = a->z + b->z * scale;
}

/* Moves a point from the space of a moby to the world. */
static __inline__ void Transform(VEC3 *dst, const Moby *moby, const VEC3 *offset)
{
    AddScaled(dst, &moby->pos, (const VEC3 *)&moby->right, offset->x);
    AddScaled(dst, dst, (const VEC3 *)&moby->forward, offset->y);
    AddScaled(dst, dst, (const VEC3 *)&moby->up, offset->z);
}

static __inline__ void ClearW(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->forward.w = 0.0f;
    m->up.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Moves a jet and remembers where it was before. */
static __inline__ void MoveJet(JET_Effect *effect, const JET_EffectConfig *config, const VEC3 *pos,
                               const VEC3 *direction, float power)
{
    CopyVector(&effect->previousPos, &effect->pos);
    CopyVector(&effect->previousDirection, &effect->direction);
    CopyVector(&effect->pos, pos);
    CopyVector(&effect->direction, direction);
    JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(effect, config, power);
}

static __inline__ void DrawJet(const JET_Effect *effect, const JET_EffectConfig *config, const MATRIX4 *m, float power)
{
    FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
        0, &effect->flares, &config->flares, 2, config->minSize + config->sizeRange * power, (const VEC3 *)&m->right,
        (const VEC3 *)&m->forward, (const VEC3 *)&m->up, &effect->pos, config->texture);
}

void Level06Box_DrawJets__FP4Moby(Moby *self)
{
    BoxState *state = self->state;
    int i;

    for (i = 0; i < 4; i++) {
        JET_Effect *jet = &state->jets[i];
        float power = 0.1f;
        MATRIX4 m;

        Negate((VEC3 *)&m.up, (const VEC3 *)&self->forward);
        CopyVector((VEC3 *)&m.forward, (const VEC3 *)&self->right);
        CopyVector((VEC3 *)&m.right, (const VEC3 *)&self->up);
        ClearW(&m);
        Transform((VEC3 *)&m.pos, self, &D_L16_002B9660[state->size][i]);
        MoveJet(jet, &D_L16_003BC868, (const VEC3 *)&m.pos, (const VEC3 *)&m.up, power);
        DrawJet(jet, &D_L16_003BC868, &m, power);
    }
}
