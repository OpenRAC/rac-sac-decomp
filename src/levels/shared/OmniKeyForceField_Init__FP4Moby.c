/* OmniKeyForceField_Init__FP4Moby -- 1396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a force field up: measures its wall from the matrix, enters it in the
 * world grid when it is closed, and ties it to its enemy wave and its lock.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;              /* 0x0C */
    int blocksPlayer;           /* 0x10 */
    int blocksCamera;           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x28];
    unsigned int id;            /* 0x30 */
    char pad_34[0x17];
    unsigned char category;     /* 0x4B */
} MobyType;

struct ApeObj;

typedef struct ApeObjVtbl {
    char pad_00[0x50];
    short findDelta;            /* 0x50 */
    short findIndex;            /* 0x52 */
    struct ApeObj *(*find)(void *self, int id);     /* 0x54 */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;           /* 0x0C */
} ApeObj;

typedef struct ForceFieldParams {
    struct Moby *lock;          /* 0x00 */
    unsigned int colors[4];     /* 0x04 */
    struct Moby *wave;          /* 0x14 */
    unsigned char updateDistance;   /* 0x18 */
} ForceFieldParams;

/* An object's entry in the world grid, kept by index. */
typedef struct WorldGridIntersectResult {
    unsigned short index;       /* 0x00 */
    unsigned char kind;         /* 0x02 */
    unsigned char grid;         /* 0x03 */
    const struct Moby *owner;   /* 0x04 */
} WorldGridIntersectResult;

typedef struct SOUND_HANDLE {
    int id;                     /* 0x00 */
} SOUND_HANDLE;

typedef struct ForceFieldState {
    WorldGridIntersectResult link;  /* 0x00 */
    MATRIX4 matrix;             /* 0x08 */
    float width;                /* 0x48 */
    float fullWidth;            /* 0x4C */
    float halfHeight;           /* 0x50 */
    float nearU;                /* 0x54 */
    float nearV;                /* 0x58 */
    float farU;                 /* 0x5C */
    float farV;                 /* 0x60 */
    SOUND_HANDLE sound;         /* 0x64 */
    unsigned char disabled;     /* 0x68 */
} ForceFieldState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[6];
    ApeObj *object;             /* 0x4C */
    char pad_50[4];
    ForceFieldParams *params;   /* 0x54 */
    ForceFieldState *state;     /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;   /* 0x74 */
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern SOUND_HANDLE G_invalidSoundHandle;
extern ApeObj *D_L04_0028AAC4;

extern float sqrtf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void OmniKeyForceField_Disable__FP4Moby(Moby *moby);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*done)(Moby *));

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ float Normalize(VEC4 *v)
{
    float length = Length(v);

    Scale(v, 1.0f / length);
    return length;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    Scale(v, length / Length(v));
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b > *a ? b : a;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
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
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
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

static __inline__ void InsertBounded(WorldGridIntersectResult *link, const VEC3 *min,
                                     const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitBounded(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->index = 0xFFFF;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddBounded(WorldGridIntersectResult *link, const Moby *owner,
                                  unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, owner))
        InsertBounded(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int OmniKeyForceField_Init__FP4Moby(Moby *self)
{
    ForceFieldParams *params = self->params;
    ForceFieldState *state = self->state;
    float size;

    if (params->lock == 0)
        return 0;
    state->fullWidth = Normalize(&self->matrix.row[1]);
    state->halfHeight = Normalize(&self->matrix.row[0]) * 0.5f;
    state->nearU = 0.0f;
    state->nearV = 0.0f;
    state->farU = 0.0f;
    state->farV = 0.0f;
    state->disabled = 0;
    state->sound = G_invalidSoundHandle;
    if (self->mode == 2)
        state->width = 0.0f;
    else
        state->width = state->fullWidth;
    self->drawFlags = 0xFFFF;
    self->updateDistance = params->updateDistance;
    self->drawDistance = params->updateDistance + 5;
    CopyMatrix(&state->matrix, &self->matrix);
    size = *Max(&state->halfHeight, &state->fullWidth);
    SetLength(&self->matrix.row[0], size);
    SetLength(&self->matrix.row[1], size);
    SetLength(&self->matrix.row[2], size);
    InitBounded(&state->link, self);
    if (self->mode == 0)
        AddBounded(&state->link, self, GetCollisionAttributes(self) | 0x10);
    self->flags |= 0x20;
    if (params->wave != 0) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave, self, OmniKeyForceField_Disable__FP4Moby);
        self->flags &= ~0x10;
    }
    if (params->lock->type->id == 0x1338F3CE)
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->lock, self, 0);
    if (D_L04_0028AAC4 == 0) {
        ApeObj *object = self->object;

        D_L04_0028AAC4 = object->vtbl->find((char *)object + object->vtbl->findDelta, 5);
    }
    return 1;
}
