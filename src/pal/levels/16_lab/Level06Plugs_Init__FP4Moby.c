/* Level06Plugs_Init__FP4Moby -- 468 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the plug's time into a rate per frame, moves the plug to the start of its
 * path and enters it into the dynamic collision grid.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/CanalSupportPost_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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

typedef struct PathPoint {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[4];
} PathPoint;

typedef struct Path {
    char pad_00[4];
    PathPoint *points;              /* 0x04 */
} Path;

typedef struct PlugsParams {
    char pad_00[4];
    Path *path;                     /* 0x04 */
    float rate;                     /* 0x08 */
} PlugsParams;

typedef struct PlugsState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 end;                       /* 0x18 */
    VEC3 start;                     /* 0x24 */
} PlugsState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[1];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    PlugsParams *params;            /* 0x54 */
    PlugsState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
};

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

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Level06Plugs_Init__FP4Moby(Moby *self)
{
    PlugsParams *params = self->params;
    PlugsState *state = self->state;
    WorldGridTransientLink *link;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    self->updateDistance = 0x3C;
    self->drawDistance = 0x3C;
    params->rate = 1.0f / (params->rate * 25.0f);
    self->timer = 0.0f;
    Copy(&state->start, &params->path->points[0].pos);
    Copy(&state->end, &params->path->points[1].pos);
    Copy(&self->pos, &state->start);
    self->phase = 0;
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
    return 1;
}
