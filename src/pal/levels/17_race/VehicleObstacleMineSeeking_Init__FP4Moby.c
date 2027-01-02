/* VehicleObstacleMineSeeking_Init__FP4Moby -- 796 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a seeking mine up: enters it in the dynamic world grid and prepares the circle it
 * swings on, its center, its first arm and the rotation of each frame.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

/* The mine's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridIntersectResult;

typedef struct SeekingMineState {
    char pad_00[0xC];
    WorldGridIntersectResult link;  /* 0x0C */
    VEC2 arm;                       /* 0x14 */
    VEC2 step;                      /* 0x1C */
    VEC3 center;                    /* 0x24 */
} SeekingMineState;

typedef struct SeekingMineParams {
    float leftReach;                /* 0x00 */
    float rightReach;               /* 0x04 */
    float period;                   /* 0x08 */
} SeekingMineParams;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef union MobyFlags {
    unsigned int word;
    struct {
        unsigned int unk_00 : 3;
        unsigned int seeThrough : 1;
        unsigned int unk_04 : 6;
        unsigned int untargetable : 1;
        unsigned int unk_0B : 21;
    } bits;
} MobyFlags;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SeekingMineParams *params;      /* 0x54 */
    SeekingMineState *state;        /* 0x58 */
    char pad_5C[8];
    MobyFlags flags;                /* 0x64 */
    char pad_68[0x13];
    unsigned char section;          /* 0x7B */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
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
    unsigned int attributes = (moby->flags.word & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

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
    return GetFormAttributes(moby, moby->flags.bits.seeThrough);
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

extern float asinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VehicleObstacleMineShared_Init__Fv(void);

/* Cosine and sine of an angle between minus and plus half a turn. */
static __inline__ void SetAngle(float angle, float *c, float *s)
{
    *c = cosf(angle);
    *s = sqrtf(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

int VehicleObstacleMineSeeking_Init__FP4Moby(Moby *self)
{
    SeekingMineState *state = self->state;
    SeekingMineParams *params = self->params;
    float radius;
    float offset;
    float angle;
    float step;
    float c;
    float s;
    float stepC;
    float stepS;
    VEC2 *arm;

    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self));
    self->flags.bits.seeThrough = 0;
    radius = (params->rightReach + params->leftReach) * 0.5f;
    offset = params->rightReach - radius;
    AddScaled(&state->center, &self->matrix.row[3], &self->matrix.row[0], offset);
    arm = &state->arm;
    angle = asinf(offset / radius);
    step = 6.2831855f / (float)(int)(params->period * 25.0f);
    SetAngle(angle, &c, &s);
    SetAngle(step, &stepC, &stepS);
    state->step.y = stepS;
    state->step.x = stepC;
    arm->x = c * radius;
    arm->y = s * radius;
    VehicleObstacleMineShared_Init__Fv();
    self->flags.word |= 0x4000000;
    self->flags.word &= ~0x2000000;
    return 1;
}
