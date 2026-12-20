/* Level08ShipBreach_Init__FP4Moby -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the object's grid link, builds its flag word, registers its
 * bounds in the near or far dynamic grid, and destroys the object pair when
 * the continue point is of kind 4.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_18FFE0.c.
 */
typedef struct { float x, y, z, w; } VEC3;
typedef struct { char pad00[0x0C]; int w0C; int w10; int w14; char pad18[0x34 - 0x18]; } Rec34;
typedef struct { char pad00[4]; Rec34 *recs; char pad08[0x4B - 8]; unsigned char b4B; } Type;
typedef struct { char pad[0x68]; } WorldGrid;

typedef struct Link {
    unsigned short h0;
    unsigned char b2;
    unsigned char b3;
    struct Moby *owner;
} Link;

typedef struct Moby {
    char pad00[0x40];
    Type *type;
    unsigned char b44;
    char pad45[0x54 - 0x45];
    struct Moby **slot;
    Link *link;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
} Moby;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Link *l, const VEC3 *a, const VEC3 *b, unsigned int fl);
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(void *m, unsigned int *a, unsigned char *c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(Link *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->b3 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int Level08ShipBreach_Init__FP4Moby(Moby *self)
{
    VEC3 a;
    VEC3 b;
    char mtx[0x40];
    unsigned char kind;
    Moby **slot;
    Link *d;
    Rec34 *rec;
    unsigned int keep;
    unsigned int bits;

    slot = self->slot;
    d = self->link;
    if (*slot == 0) {
        return 0;
    }
    d->b2 = 2;
    d->h0 = 0xFFFF;
    d->owner = self;
    rec = self->type->recs + self->b44;
    keep = self->flags & 0x1420;
    bits = keep | 1;
    if (rec->w0C != 0)
        bits = keep | 0x81;
    if (rec->w10 != 0)
        bits |= 0x100;
    if (rec->w14 != 0)
        bits |= 0x200;
    if (self->type->b4B == 1)
        bits |= 0x800;
    if ((self->flags >> 3) & 1)
        bits |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&a, &b, self) != 0) {
        spawn(d, &a, &b, bits, isFar(&a, &b));
    }
    if (LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(mtx, 0, &kind) != 0) {
        if (kind == 4) {
            MOBY_DestroyMoby__FP4MobybN21(*slot, 0, 0, 1);
            MOBY_DestroyMoby__FP4MobybN21(self, 0, 0, 1);
        }
    }
    return 1;
}
