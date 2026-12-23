/* Lvl02GuyWire_Init__FP4Moby -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises a guy wire: checks that its form and parameters are usable,
 * registers its collision box in the near or far dynamic grid and stores the
 * attachment point ahead of the object. Returns 0 when something is missing.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC3;

typedef struct {
    char pad_00[4];
    int count_04;
} FormPart;

typedef struct {
    char pad_00[4];
    int field_04;
    char pad_08[4];
    int field_0C;
    int field_10;
    int field_14;
    FormPart *part_18;
    char pad_1C[0x18];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;
    char pad_08[0x43];
    unsigned char field_4B;
} MobyType;

typedef struct Moby Moby;

typedef struct {
    unsigned short field_00;
    unsigned char field_02;
    unsigned char grid_03;
    Moby *owner_04;
    char pad_08[0x120];
    VEC3 anchor_128;
} GuyWireState;

typedef struct {
    int field_00;
} GuyWireParams;

struct Moby {
    char pad_00[0x10];
    VEC3 forward;
    VEC3 up;
    VEC3 pos;
    MobyType *type;
    unsigned char form;
    unsigned char mode;
    unsigned char phase;
    char pad_47[0xD];
    GuyWireParams *params;
    GuyWireState *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GuyWireState *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void addToGrid(GuyWireState *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid_03 = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int isLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void addScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

int Lvl02GuyWire_Init__FP4Moby(Moby *self)
{
    GuyWireParams *params = self->params;
    GuyWireState *state = self->state;
    MobyForm *form = &self->type->forms[self->form];
    MobyForm *collision;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    if (form == 0 || form->field_04 == 0 || form->part_18 == 0 || form->part_18->count_04 == 0 || params->field_00 == 0) {
        return 0;
    }
    self->flags |= 0x400;
    state->field_02 = 2;
    state->field_00 = 0xFFFF;
    state->owner_04 = self;
    collision = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (collision->field_0C != 0) {
        attributes |= 0x80;
    }
    if (collision->field_10 != 0) {
        attributes |= 0x100;
    }
    if (collision->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        addToGrid(state, &min, &max, attributes, isLarge(&min, &max));
    }
    addScaled(&state->anchor_128, &self->pos, &self->forward, 1.75f);
    self->phase = 0;
    return 1;
}
