/* VehicleObstacleMine_Init__FP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the mine's collision link, adds the mine to the near or far dynamic
 * grid by the size of its box, initializes the data that all mines share and
 * sets the object flags.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;                   /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct GridLink {
    unsigned short index;                   /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char isLarge;                  /* 0x03 */
    Moby *owner;                            /* 0x04 */
} GridLink;

typedef struct VehicleObstacleMineState {
    char pad_00[0xC];
    GridLink link;                          /* 0x0C */
} VehicleObstacleMineState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    VehicleObstacleMineState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void VehicleObstacleMineShared_Init__Fv(void);

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float width = max->x - min->x;
    float depth = max->z - min->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void AddToGrid(GridLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int isLarge)
{
    link->isLarge = isLarge;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[isLarge], link, min, max, attributes);
}

int VehicleObstacleMine_Init__FP4Moby(Moby *self)
{
    GridLink *link = &self->state->link;
    MobyForm *form;
    VEC3 min __attribute__((aligned(16)));
    VEC3 max __attribute__((aligned(16)));
    unsigned int attributes;
    int isSolid;

    link->kind = 2;
    link->owner = self;
    link->index = 0xFFFF;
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
    isSolid = ((unsigned int)self->flags >> 3) & 1;
    if (isSolid)
        attributes |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    self->flags &= ~8;
    VehicleObstacleMineShared_Init__Fv();
    self->flags |= 0x4000000;
    self->flags &= ~0x2000000;
    return 1;
}
