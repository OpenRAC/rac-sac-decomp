/* TreehouseMonocleTarget_Init__FP4Moby -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the monocle target up: enters it in the dynamic world grid, starts its
 * animation and shrinks the two models that are too large.
 *
 * The original code copies the old scale into the new one first and overwrites
 * that copy before anything reads it, in both cases; the source keeps this.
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
    char pad_18[8];
    unsigned int name;              /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

/* A vector that is copied as one 16-byte value. */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    VEC3 v;                         /* 0x00 */
    u128 quad;                      /* 0x00 */
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                    /* 0x90 */
    unsigned long long unk_A0 : 34; /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A4 : 29;
} ApeObj;

struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[1];
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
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

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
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

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitStatic(WorldGridIntersectResult *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->cell = 0xFFFF;
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct MonocleTargetState {
    int unk_00;                     /* 0x00 */
    WorldGridIntersectResult link;  /* 0x04 */
    float startFrame;               /* 0x0C */
} MonocleTargetState;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop,
                                               int restart, float start);
extern void TreehouseMonocleTarget_PostAnimCallback__FP4Moby(Moby *moby);

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ unsigned char IsNearVector(const VEC3 *a, const VEC3 *b, float epsilon)
{
    Bool8 near;

    near.value = 0;
    if (IsNear(a->x, b->x, epsilon) && IsNear(a->y, b->y, epsilon) && IsNear(a->z, b->z, epsilon))
        near.value = 1;
    return near.value;
}

static __inline__ VEC3 *AsVec3(AVec3 *a)
{
    return &a->v;
}

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVector(AVec3 *to, const AVec3 *from)
{
    to->quad = from->quad;
}

static __inline__ void SetObjectScale(ApeObj *object, const AVec3 *scale)
{
    unsigned char unit;

    CopyVector(&object->scale, scale);
    unit = IsNearVector(&object->scale.v, &_10AVec3Const$ONE.v, 0.00001f);
    object->scaled = !unit;
    Dirty__6ApeObj(object);
}

static __inline__ void SetUniformScale(ApeObj *object, float size)
{
    AVec3 scale;
    AVec3 uniform;

    CopyVector(&scale, &object->scale);
    SetVector(AsVec3(&uniform), size, size, size);
    CopyVector(&scale, &uniform);
    SetObjectScale(object, &scale);
}

int TreehouseMonocleTarget_Init__FP4Moby(Moby *self)
{
    MonocleTargetState *state = self->state;

    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x4010);
    state->unk_00 = 0;
    self->anim->postAnim = TreehouseMonocleTarget_PostAnimCallback__FP4Moby;
    self->flags |= 0x4400;
    state->startFrame = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, state->startFrame);
    if (self->type->forms[self->form].name == 0x985C7186) {
        if (self->object != 0)
            SetUniformScale(self->object, 0.4f);
    } else if (self->type->forms[self->form].name == 0x9EEF046C) {
        if (self->object != 0)
            SetUniformScale(self->object, 0.36f);
        self->drawFlags = 0xFFFE;
        self->matrix.row[3].y += 0.17f;
    }
    return 1;
}

