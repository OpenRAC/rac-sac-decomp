/* BoltCrankBolt_Init__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the crank bolt: nudges its height, sets up its dynamic-grid query,
 * builds the query's box from the linked actor's position and offsets, builds
 * the grid flag word from the actor's model part and adds the query to the
 * dynamic grid. Returns 1.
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
    unsigned char pad_45[0x58 - 0x45];
    Query *query;               /* 0x58 */
    unsigned char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    unsigned char pad_68[0x70 - 0x68];
    int w_70;                   /* 0x70 */
} LinkedActor;

struct Query {
    unsigned char pad_00[3];
    unsigned char activeRegion; /* 0x03 */
    LinkedActor *owner;         /* 0x04 */
    Vec3 minOffset;             /* 0x08 */
    Vec3 maxOffset;             /* 0x14 */
    unsigned char region;       /* 0x20 */
    unsigned char pad_21;
    unsigned short extraFlags;  /* 0x22 */
    float f_24;                 /* 0x24 */
    float f_28;                 /* 0x28 */
};

extern char G_dynaGrid[];

extern void DynaGridMobyBounded_Setup__FP19DynaGridMobyBoundedP4Moby25DynaGridMobyBoundedRotatei(Query *q, LinkedActor *m, int rotate, int i);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(char *grid, Query *q, Vec3 *a, Vec3 *b, unsigned int flags);

static __inline__ void add_position(Vec3 *out, const Vec3 *offset, const Vec3 *position)
{
    out->x = offset->x + position->x;
    out->y = offset->y + position->y;
    out->z = offset->z + position->z;
}

int BoltCrankBolt_Init__FP4Moby(LinkedActor *self)
{
    Query *q;
    LinkedActor *owner;
    Model *model;
    ModelPart *part;
    Vec3 min;
    Vec3 max;
    unsigned int base;
    unsigned int alt;
    unsigned int flags;
    unsigned char region;
    float height;

    self->position.y = self->position.y + 0.25f;
    self->w_70 = 0;
    self->flags |= 0x1000;
    q = self->query;
    DynaGridMobyBounded_Setup__FP19DynaGridMobyBoundedP4Moby25DynaGridMobyBoundedRotatei(q, self, 1, 0);
    owner = q->owner;
    add_position(&min, &q->minOffset, &owner->position);
    add_position(&max, &q->maxOffset, &owner->position);
    model = owner->model;
    part = &model->parts[owner->part];
    base = owner->flags & 0x1420;
    alt = base | 1;
    flags = base | 0x81;
    if (part->solid == 0) {
        flags = alt;
    }
    if (part->mask1 != 0) {
        flags |= 0x100;
    }
    if (part->mask2 != 0) {
        flags |= 0x200;
    }
    if (model->type == 1) {
        flags |= 0x800;
    }
    if (((owner->flags >> 3) & 1) != 0) {
        flags |= 0x400;
    }
    region = q->region;
    q->activeRegion = region;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(G_dynaGrid + region * 0x68, q, &min, &max, flags | q->extraFlags);
    height = self->position.y;
    q->f_24 = 0.25f;
    q->f_28 = height;
    return 1;
}
