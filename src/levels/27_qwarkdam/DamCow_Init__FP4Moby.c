/* DamCow_Init__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a cow: links it into the dynamic world grid by its collision box
 * and clears its motion state.
 *
 * Adapted from rac-sac-decomp src/levels/31_treehouse/BeeDog_Init__FP4Moby.c.
 */

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[0xC];
    int unk_0C; /* 0x0C */
    int unk_10; /* 0x10 */
    int unk_14; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;        /* 0x04 */
    char pad_08[0x43];
    unsigned char category; /* 0x4B */
} MobyType;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const struct Moby *owner;                 /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    WorldGridTransientLink link; /* 0x00 */
    char pad_18[0xC];
    int unk_24;                  /* 0x24 */
    char pad_28[0xC];
    float unk_34;                /* 0x34 */
    float unk_38;                /* 0x38 */
    unsigned char unk_3C;        /* 0x3C */
    unsigned char unk_3D;        /* 0x3D */
} State;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    State *state;       /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x10];
    unsigned int unk_78 : 16;   /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);
extern VEC4 g_zeroVec3;

static __inline__ int IsLarge(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

int DamCow_Init__FP4Moby(Moby *self)
{
    State *state;
    MobyForm *form;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    unsigned int gridAttributes;
    unsigned int base;
    unsigned int reduced;

    state = self->state;
    state->link.kind = 2;
    state->link.owner = self;
    state->link.previous = 0;
    state->link.next = 0;
    form = &self->type->forms[self->form];
    base = self->flags & 0x1420;
    reduced = base | 1;
    attributes = base | 0x81;
    if (form->unk_0C == 0) {
        attributes = reduced;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    gridAttributes = attributes | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(&state->link, &min, &max, gridAttributes, IsLarge(&min, &max));
    }
    self->flags |= 0x800000;
    state->unk_24 = 0;
    state->unk_3C = 0;
    state->unk_3D = 0;
    state->unk_34 = g_zeroVec3.x;
    state->unk_38 = g_zeroVec3.z;
    self->unk_78_16 = 2;
    return 1;
}
