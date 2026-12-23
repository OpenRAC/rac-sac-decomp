/* Lvl04BarrelHolder_Init__FP4Moby -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the barrels of the holder one behind the other along its up axis, each
 * with its own curve and trigger, then registers the holder in the dynamic grid.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;
typedef struct Curve Curve;
typedef struct Trigger Trigger;

typedef struct {
    char pad_00[0xC];
    int unk_0C;                 /* 0x0C */
    int unk_10;                 /* 0x10 */
    int unk_14;                 /* 0x14 */
    char pad_18[0x34 - 0x18];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x4B - 8];
    unsigned char category;     /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    Moby *owner;                              /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    Curve *curves[6];           /* 0x00 */
    Trigger *triggers[6];       /* 0x18 */
} HolderParams;

typedef struct {
    WorldGridTransientLink link; /* 0x00 */
    Moby *barrels[6];            /* 0x18 */
    unsigned char unk_30;        /* 0x30 */
} HolderState;

struct Moby {
    char pad_00[0x20];
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    HolderParams *params;       /* 0x54 */
    HolderState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x77 - 0x68];
    unsigned char updateDistance; /* 0x77 */
};

extern WorldGrid G_dynaGrid[];

extern Moby *Lvl04Barrel_Spawn__FP4MobyPC4VEC4P5CurveP7Trigger(Moby *holder, const VEC4 *pos, Curve *curve, Trigger *trigger);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC4 *min, VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC4 *min, VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void RegisterInGrid(Moby *self, WorldGridTransientLink *link)
{
    MobyForm *form;
    unsigned int attributes;
    VEC4 min;
    VEC4 max;

    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->unk_0C != 0) {
        attributes |= 0x80;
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

int Lvl04BarrelHolder_Init__FP4Moby(Moby *self)
{
    HolderState *state = self->state;
    HolderParams *params = self->params;
    unsigned int i;
    VEC4 pos;

    state->unk_30 = 0;
    for (i = 0; i < 6; i++) {
        if (params->curves[i] != 0) {
            AddScaled(&pos, &self->pos, &self->up, (i * 2 + 1) * -0.834f);
            state->barrels[i] = Lvl04Barrel_Spawn__FP4MobyPC4VEC4P5CurveP7Trigger(self, &pos, params->curves[i], params->triggers[i]);
        }
    }
    self->updateDistance = 60;
    self->flags |= 0x10;
    InitLink(&state->link, self);
    RegisterInGrid(self, &state->link);
    return 1;
}
