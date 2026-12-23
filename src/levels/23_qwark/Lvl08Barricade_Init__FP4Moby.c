/* Lvl08Barricade_Init__FP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises a barricade: adds its collision box to the near or far dynamic
 * grid and, when it is linked to an enemy wave, registers itself to explode with it.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0xC];
    int solidMesh;                   /* 0x0C */
    int blocksPlayer;                /* 0x10 */
    int blocksCamera;                /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;                 /* 0x04 */
    char pad_08[0x43];
    unsigned char category;          /* 0x4B */
} MobyType;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    unsigned short index;            /* 0x00 */
    unsigned char kind;              /* 0x02 */
    unsigned char grid;              /* 0x03 */
    Moby *owner;                     /* 0x04 */
} WorldGridIntersectResult;

typedef struct {
    Moby *moby;                      /* 0x00 */
} MobyLink;

typedef struct {
    MobyLink wave;                   /* 0x00 */
} BarricadeParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                  /* 0x40 */
    unsigned char form;              /* 0x44 */
    char pad_45[0xF];
    BarricadeParams *params;         /* 0x54 */
    WorldGridIntersectResult *state; /* 0x58 */
    char pad_5C[8];
    int flags;                       /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;        /* 0x74 */
};

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void Lvl08Barricade_Explode__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *));

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
                                 unsigned int attributes, int index)
{
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[index], link, min, max, attributes);
}

int Lvl08Barricade_Init__FP4Moby(Moby *self)
{
    WorldGridIntersectResult *link = self->state;
    BarricadeParams *p = self->params;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    link->kind = 2;
    link->index = 0xFFFF;
    link->owner = self;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->solidMesh != 0) {
        attributes |= 0x80;
    }
    if (form->blocksPlayer != 0) {
        attributes |= 0x100;
    }
    if (form->blocksCamera != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    if (((unsigned int)self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
    self->drawFlags = 0xFFFE;
    if (MOBY_InitMobyLink__FP8MobyLinkb(&p->wave, 0)) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(p->wave.moby, self, Lvl08Barricade_Explode__FP4Moby);
        self->flags &= ~0x20;
    }
    return 1;
}
