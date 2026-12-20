/* BoltCrankBolt_Incomplete__FP4Moby -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the bolt is in state 2, re-registers its grid entry at its owner's position (world-space start and end points, packed flag bits), then marks it state 1.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_136410.c.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *tbl;
    char pad08[0x43];
    unsigned char cat;         /* 0x4B */
} Kind;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Kind *kind;
    unsigned char idx;
    char pad45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short id;
    unsigned char pad02;
    unsigned char slot;
    Owner *owner;
    Vec3 p0;
    Vec3 p1;
    unsigned char sel;
    unsigned char pad21;
    unsigned short extra;
    float f24;
} Link;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    Link *link;
    char pad5C[0x14];
    float f70;
} Moby;

typedef struct {
    char pad68[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *g, unsigned int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Link *l, Vec3 *a, Vec3 *b, unsigned int bits);

static __inline__ void Add3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Release(WorldGrid *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

void BoltCrankBolt_Incomplete__FP4Moby(Moby *self)
{
    Link *l;
    Owner *own;
    Vec3 a;
    Vec3 b;
    Entry *ent;
    unsigned int fl;
    unsigned int keep;
    unsigned int bits;
    unsigned int sel;
    unsigned int flags;

    if (self->state == 2) {
        self->f70 = 20.0f;
        l = self->link;
        own = l->owner;
        Add3(&a, &l->p0, &own->pos);
        Add3(&b, &l->p1, &own->pos);
        fl = own->flags;
        ent = own->kind->tbl + own->idx;
        keep = fl & 0x1420;
        bits = keep | 0x81;
        keep |= 1;
        if (ent->w0C == 0) {
            bits = keep;
        }
        if (ent->w10 != 0) {
            bits |= 0x100;
        }
        if (ent->w14 != 0) {
            bits |= 0x200;
        }
        if (own->kind->cat == 1) {
            bits |= 0x800;
        }
        if ((fl >> 3) & 1) {
            bits |= 0x400;
        }
        flags = bits | l->extra;
        sel = l->sel;
        Release(&G_dynaGrid[l->slot], &l->id);
        l->slot = sel;
        WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[sel], l, &a, &b, flags);
        self->state = 1;
        l->f24 = -0.5f;
    }
}
