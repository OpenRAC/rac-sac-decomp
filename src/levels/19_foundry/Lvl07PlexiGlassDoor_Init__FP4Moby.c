/* Lvl07PlexiGlassDoor_Init__FP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the object's collision link: builds the attribute word from the moby's
 * flags and its current form, adds the link to the near or far dynamic grid
 * according to the size of the bounding box, then sets the update distance.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/CanalSupportPost_Init__FP4Moby.c.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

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
    unsigned char field_4B;     /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const Moby *owner;                        /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    WorldGridTransientLink *link;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xF];
    unsigned char updateDistance;   /* 0x77 */
};

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC4 *min, VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC4 *min, VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

int Lvl07PlexiGlassDoor_Init__FP4Moby(Moby *self)
{
    WorldGridTransientLink *link;
    MobyForm *form;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;

    link = self->link;
    link->kind = 2;
    link->owner = self;
    link->previous = 0;
    link->next = 0;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->field_0C != 0)
        attributes |= 0x80;
    if (form->field_10 != 0)
        attributes |= 0x100;
    if (form->field_14 != 0)
        attributes |= 0x200;
    if (self->type->field_4B == 1)
        attributes |= 0x800;
    if ((self->flags >> 3) & 1)
        attributes |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self))
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    self->updateDistance = 0x46;
    self->flags |= 0x10;
    return 1;
}
