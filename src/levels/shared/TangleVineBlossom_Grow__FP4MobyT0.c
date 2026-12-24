/* TangleVineBlossom_Grow__FP4MobyT0 -- 1448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the landed blossom: starts its animation, enters it in the collision grid,
 * creates its audio event and spreads roots around it.
 * The fourth component of the first axis of each root is cleared twice, as in the original.
 * The same animation is also set twice with the same arguments, as in the original.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct MoverMoby {
    char pad_00[0x70];
} MoverMoby;

typedef struct BlossomState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 velocity;                  /* 0x18 */
    VEC3 carriedVelocity;           /* 0x24 */
    float scale;                    /* 0x30 */
    float scaleSpeed;               /* 0x34 */
    int unk_38;                     /* 0x38 */
    int unk_3C;                     /* 0x3C */
    struct AudioEvent *audio;       /* 0x40 */
    MoverMoby mover;                /* 0x44 */
    float wiltEmission;             /* 0xB4 */
    float idleEmission;             /* 0xB8 */
} BlossomState;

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
    char pad_46[0x12];
    struct BlossomState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct AudioEventConfig {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned int unk_10;            /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
} AudioEventConfig;

extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern WorldGrid G_dynaGrid[];
extern SOUND_ASSET_HANDLE D_L01_003B0D60[2];
extern const float D_L01_002ADD50[];
extern const AudioEventConfig D_L01_002ADD90;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int b, float distance,
    unsigned char c, int d);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(
    float a, float b, float c, float d, const VEC4 *position, unsigned int e, int f);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);
extern void TangleVineRoots_SetFloorMoby__FP4MobyT0(Moby *self, Moby *floor);

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void ScaleTo(VEC4 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (length2 < 9.5367431640625e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(length2);
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length2 < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(length2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *forward, const VEC3 *up)
{
    Copy(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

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

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                  unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max,
                                                                   attributes);
}

static __inline__ void AddLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ float Random(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float range)
{
    return Random() * range + low;
}

void TangleVineBlossom_Grow__FP4MobyT0(Moby *self, Moby *floor)
{
    int level = GADGET_GetData__FUi(13)->level;
    BlossomState *state = self->state;
    int sound = level >= 3;
    unsigned int numRoots;
    unsigned int i;

    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0D60[sound], 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    MOBY_SnapMobyAnim__FP4MobyUif(self, 1, 0.0f);
    self->timer = D_L01_002ADD50[GADGET_GetData__FUi(13)->level];
    self->mode = 2;
    MOBY_SnapMobyAnim__FP4MobyUif(self, 1, 0.0f);
    state->scale = 1.0f;
    Copy(&self->matrix.right, &G_LeftVector);
    ScaleTo(&self->matrix.up, &G_UpVector, state->scale);
    ScaleTo(&self->matrix.forward, &G_AtVector, state->scale);
    AddLink(&state->link, GetCollisionAttributes(self) | 0x10);
    numRoots = level * 2;
    i = 0;
    state->audio = AudioEvent_Create__FffffPC4VEC3Uib(
        D_L01_002ADD90.unk_00, D_L01_002ADD90.unk_04, D_L01_002ADD90.unk_08, D_L01_002ADD90.unk_0C,
        &self->matrix.pos, D_L01_002ADD90.unk_10, D_L01_002ADD90.unk_14);
    for (; i < numRoots; i++) {
        VEC3 offset;
        MATRIX4 matrix;
        Moby *roots;
        float angle = Random() * 2.0f * 3.14159274f;

        offset.x = cosf(angle);
        offset.z = sinf(angle);
        offset.y = 0.0f;
        BuildBasis(&matrix, &offset, &G_UpVector);
        SetAffine(&matrix);
        SetLength(&offset, RandomRange(0.25f, 1.75f));
        Subtract(&offset, &self->matrix.pos, &offset);
        Copy(&matrix.pos, &offset);
        roots = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x023DE27B, 0x023DE27B, &matrix, 0);
        if (roots != 0) {
            TangleVineRoots_SetFloorMoby__FP4MobyT0(roots, floor);
        }
    }
}
