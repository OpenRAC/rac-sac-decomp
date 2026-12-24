/* Level08Fan_Init__FP4Moby -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the fan's air stream, enters the fan into the dynamic collision grid
 * and works out the count and the cap share of the tangle effect from the surface
 * of its shape, a sphere or a cylinder.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/CanalSupportPost_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} __attribute__((aligned(16))) VEC3;

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;                   /* 0x0C */
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct FanParams {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
    char pad_10[4];
    unsigned char field_14;         /* 0x14 */
} FanParams;

typedef struct FanState {
    WorldGridTransientLink link;    /* 0x00 */
    float field_18;                 /* 0x18 */
    float distance;                 /* 0x1C */
    char pad_20[0xC];
    float field_2C;                 /* 0x2C */
    float field_30;                 /* 0x30 */
    float speed;                    /* 0x34 */
} FanState;

typedef struct TangleGrowthConfig {
    int field_00;                   /* 0x00 */
    int shape;                      /* 0x04 */
    float radius;                   /* 0x08 */
    float height;                   /* 0x0C */
    float density;                  /* 0x10 */
    float field_14;                 /* 0x14 */
    float count;                    /* 0x18 */
    float capShare;                 /* 0x1C */
} TangleGrowthConfig;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    FanParams *params;              /* 0x54 */
    FanState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
};

extern TangleGrowthConfig g_pLvl08Fan_tangleEffectConf;
extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InitGrowth(TangleGrowthConfig *config)
{
    float area = 0.0f;

    switch (config->shape) {
    case 0:
        area = config->radius * 12.566371f * config->radius;
        config->capShare = 1.0f;
        break;
    case 1: {
        float cap = config->radius * 3.14159274f * config->radius;

        area = cap + config->radius * 6.28318548f * config->height;
        config->capShare = cap / area;
        break;
    }
    }
    config->count = area * config->density;
    config->capShare = config->capShare * config->field_14;
}

int Level08Fan_Init__FP4Moby(Moby *self)
{
    FanState *state = self->state;
    FanParams *params = self->params;
    WorldGridTransientLink *link;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    self->drawDistance = 0x55;
    state->field_18 = 0.0f;
    state->distance = 0.0f;
    state->speed = 0.0f;
    state->field_2C = params->field_04 / params->field_0C * 1.25f;
    state->field_30 = params->field_08 / params->field_0C * -1.25f;
    link = &state->link;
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
    if (self->type->category == 1)
        attributes |= 0x800;
    if ((self->flags >> 3) & 1)
        attributes |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self))
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    if (!params->field_14)
        self->drawFlags = 2;
    InitGrowth(&g_pLvl08Fan_tangleEffectConf);
    return 1;
}
