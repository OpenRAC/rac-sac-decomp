/* Puddle_Init__FP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the puddle's link record, builds the grid flag word from its form,
 * adds its collision box to the near or far dynamic grid and marks the puddle when
 * its up vector is not of unit length. Always returns 1.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} __attribute__((aligned(16))) VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;           /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridIntersectResult {
    unsigned short unk_00;          /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    Moby *owner;                    /* 0x04 */
} WorldGridIntersectResult;

struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_30[0x10];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    WorldGridIntersectResult *link; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void AddToGrid(WorldGridIntersectResult *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsUnit(const VEC3 *v)
{
    Bool unit;

    unit.value = __builtin_fabsf(LengthSquared(v) - 1.0f) <= 0.00001f;
    return unit;
}

int Puddle_Init__FP4Moby(Moby *self)
{
    WorldGridIntersectResult *link;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;
    int bit;

    link = self->link;
    link->kind = 2;
    link->unk_00 = 0xFFFF;
    link->owner = self;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->unk_0C != 0)
        attributes |= 0x80;
    if (form->unk_10 != 0)
        attributes |= 0x100;
    if (form->unk_14 != 0)
        attributes |= 0x200;
    if (self->type->unk_4B == 1)
        attributes |= 0x800;
    bit = (self->flags >> 3) & 1;
    if (bit != 0)
        attributes |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self))
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    if (!IsUnit(&self->up).value)
        self->flags |= 0x800000;
    return 1;
}
