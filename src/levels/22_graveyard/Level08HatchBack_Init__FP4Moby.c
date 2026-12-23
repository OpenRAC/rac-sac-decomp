/* Level08HatchBack_Init__FP4Moby -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the hatch back's collision link, derives its grid attributes from the
 * model form and the object flags, and adds it to the dynamic grid that suits
 * its size.
 *
 * Adapted from rac-sac-decomp src/levels/22_graveyard/Level08Elevator_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;               /* 0x0C */
    int field_10;               /* 0x10 */
    int field_14;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char category;     /* 0x4B */
} MobyType;

struct Moby;

typedef struct WorldGridIntersectResult {
    unsigned short index;       /* 0x00 */
    unsigned char kind;         /* 0x02 */
    unsigned char grid;         /* 0x03 */
    struct Moby *owner;         /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x13];
    WorldGridIntersectResult *link; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

int Level08HatchBack_Init__FP4Moby(Moby *self)
{
    WorldGridIntersectResult *link = self->link;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    link->kind = 2;
    link->index = 0xFFFF;
    link->owner = self;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->field_0C != 0) {
        attributes |= 0x80;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
    return 1;
}
