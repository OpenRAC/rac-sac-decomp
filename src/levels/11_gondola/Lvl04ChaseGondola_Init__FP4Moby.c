/* Lvl04ChaseGondola_Init__FP4Moby -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the chase gondola up: its entry in the dynamic world grid, a slightly
 * random heading and its seven engine flames.
 *
 * Adapted from rac-sac-decomp src/levels/19_foundry/Lvl07PileOfLucre_Init__FP4Moby.c.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct SOUND_HANDLE {
    int id;                         /* 0x00 */
} SOUND_HANDLE;

/* One jet flame: its flare cluster and the ends of its last two frames. */
typedef struct JET_Effect {
    char pad_00[0x30];
    VEC3 previousPos;               /* 0x30 */
    VEC3 previousDir;               /* 0x3C */
    VEC3 pos;                       /* 0x48 */
    VEC3 dir;                       /* 0x54 */
    float phase[2];                 /* 0x60 */
} JET_Effect;

typedef struct JET_EffectConfig {
    char pad_00[4];
    unsigned int texture;           /* 0x04 */
    float minSize;                  /* 0x08 */
    float sizeRange;                /* 0x0C */
    char flares[0x190];             /* 0x10 */
} JET_EffectConfig;

typedef struct ChaseGondolaState {
    WorldGridTransientLink link;    /* 0x00 */
    int unk_18;                     /* 0x18 */
    int unk_1C;                     /* 0x1C */
    VEC3 unk_20;                    /* 0x20 */
    float unk_2C;                   /* 0x2C */
    int unk_30;                     /* 0x30 */
    unsigned char unk_34;           /* 0x34 */
    VEC3 unk_38;                    /* 0x38 */
    VEC3 unk_44;                    /* 0x44 */
    VEC3 unk_50;                    /* 0x50 */
    VEC3 direction;                 /* 0x5C */
    char pad_68[4];
    unsigned char enginesOn;        /* 0x6C */
    unsigned char unk_6D;           /* 0x6D */
    SOUND_HANDLE sounds[2];         /* 0x70 */
    JET_Effect jets[7];             /* 0x78 */
} ChaseGondolaState;

extern const VEC3 D_L11_002C5F58[7];
extern const int D_L11_002C5FB0[7];
extern JET_EffectConfig D_L11_003C9C40[];

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern SOUND_HANDLE G_invalidSoundHandle;
extern int rand(void);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(
    JET_Effect *effect, const JET_EffectConfig *config, const VEC3 *pos, const VEC3 *dir);
extern void Lvl04Gondola_SetupMeshGroup__FP4Mobyb(Moby *moby, int damaged);

static __inline__ void ClearVector(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NegateVector(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *axis, float scale)
{
    v->x += axis->x * scale;
    v->y += axis->y * scale;
    v->z += axis->z * scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* Random number between two ends. */
static __inline__ float RandomRange(float from, float to)
{
    return (float)rand() * 4.65661287e-10f * (to - from) + from;
}

int Lvl04ChaseGondola_Init__FP4Moby(Moby *self)
{
    ChaseGondolaState *state = self->state;
    unsigned int i;

    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));
    ClearVector(&state->unk_20);
    ClearVector(&state->unk_38);
    ClearVector(&state->unk_44);
    ClearVector(&state->unk_50);
    state->enginesOn = 1;
    state->unk_2C = 0.2f;
    state->unk_18 = 0;
    state->unk_1C = 0;
    state->unk_34 = 0;
    state->unk_6D = 0;
    state->unk_30 = 0;
    state->sounds[0] = G_invalidSoundHandle;
    state->sounds[1] = G_invalidSoundHandle;
    CopyVector(&state->direction, (const VEC3 *)&self->matrix.row[2]);
    AddScaled(&state->direction, (const VEC3 *)&self->matrix.row[0], RandomRange(-0.5f, 0.5f));
    AddScaled(&state->direction, (const VEC3 *)&self->matrix.row[1], RandomRange(0.0f, -0.5f));
    Normalize(&state->direction);
    for (i = 0; i < 7; i++) {
        VEC3 pos;
        VEC3 dir;

        NegateVector(&dir, (const VEC3 *)&self->matrix.row[2]);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L11_002C5F58[i]);
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(
            &state->jets[i], &D_L11_003C9C40[D_L11_002C5FB0[i]], &pos, &dir);
    }
    Lvl04Gondola_SetupMeshGroup__FP4Mobyb(self, 0);
    return 1;
}
