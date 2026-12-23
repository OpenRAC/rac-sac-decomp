/* BoltCrankBolt_Update__FP4Mobyf -- 944 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the crank bolt down or up a little on every update while its timer runs,
 * according to its mode, and registers its box again with the dynamic grid.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad_00[0xC];
    int solid;                  /* 0x0C */
    int mask1;                  /* 0x10 */
    int mask2;                  /* 0x14 */
    unsigned char pad_18[0x34 - 0x18];
} ModelPart;

typedef struct {
    unsigned char pad_00[4];
    ModelPart *parts;           /* 0x04 */
    unsigned char pad_08[0x4B - 0x08];
    unsigned char type;         /* 0x4B */
} Model;

typedef struct Query Query;

typedef struct {
    unsigned char pad_00[0x30];
    Vec3 position;              /* 0x30 */
    unsigned char pad_3C[4];
    Model *model;               /* 0x40 */
    unsigned char part;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char pad_46[0x58 - 0x46];
    Query *query;               /* 0x58 */
    unsigned char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    unsigned char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
} Moby;

struct Query {
    unsigned short slot;        /* 0x00 */
    unsigned char pad_02;
    unsigned char activeRegion; /* 0x03 */
    Moby *owner;         /* 0x04 */
    Vec3 minOffset;             /* 0x08 */
    Vec3 maxOffset;             /* 0x14 */
    unsigned char region;       /* 0x20 */
    unsigned char pad_21;
    unsigned short extraFlags;  /* 0x22 */
    float height;               /* 0x24 */
    float baseHeight;           /* 0x28 */
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, unsigned int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, Query *q, Vec3 *a, Vec3 *b, unsigned int flags);

static __inline__ void Add(Vec3 *out, const Vec3 *offset, const Vec3 *position)
{
    out->x = offset->x + position->x;
    out->y = offset->y + position->y;
    out->z = offset->z + position->z;
}

static __inline__ void Release(WorldGrid *grid, unsigned short *slot)
{
    if (*slot != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *slot);
        *slot = 0xFFFF;
    }
}

static __inline__ void Refresh(Query *q)
{
    Moby *owner;
    ModelPart *part;
    Vec3 min;
    Vec3 max;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned int all;
    unsigned char region;

    owner = q->owner;
    Add(&min, &q->minOffset, &owner->position);
    Add(&max, &q->maxOffset, &owner->position);
    part = &owner->model->parts[owner->part];
    base = owner->flags & 0x1420;
    plain = base | 1;
    flags = base | 0x81;
    if (part->solid == 0)
        flags = plain;
    if (part->mask1 != 0)
        flags |= 0x100;
    if (part->mask2 != 0)
        flags |= 0x200;
    if (owner->model->type == 1)
        flags |= 0x800;
    if (owner->flags >> 3 & 1)
        flags |= 0x400;
    region = q->region;
    all = flags | q->extraFlags;
    Release(&G_dynaGrid[q->activeRegion], &q->slot);
    q->activeRegion = region;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[region], q, &min, &max, all);
}

void BoltCrankBolt_Update__FP4Mobyf(Moby *self, float dt)
{
    Query *q = self->query;

    if (self->mode == 2 && self->timer != 0.0f) {
        q->height -= 0.025f;
        self->position.y = q->baseHeight + q->height;
        Refresh(q);
        self->timer -= 1.0f;
        if (self->timer < 0.0f)
            self->timer = 0.0f;
    }
    if (self->mode == 1 && self->timer != 0.0f) {
        q->height += 0.025f;
        self->position.y = q->baseHeight + q->height;
        Refresh(q);
        self->timer -= 1.0f;
        if (self->timer < 0.0f)
            self->timer = 0.0f;
    }
}
