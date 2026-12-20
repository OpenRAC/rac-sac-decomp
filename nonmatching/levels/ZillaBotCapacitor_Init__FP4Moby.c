/* ZillaBotCapacitor_Init__FP4Moby -- 408 bytes. LEVEL5.REL 0x0D7E58 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * split/disguised expression with steering locals (keep, alt, bits2,
 * scale): keep = flags & 0x1420; alt = keep | 1; bits = keep | 0x81; if
 * (w0C == 0) bits = alt; ... bits2 = bits | 0x1000; scale =
 * D_L05_00237B20;.
 * Without it: register-allocation differences in the flag-building block.
 *
 * Initialises the object's grid link, builds its flag word, registers its
 * bounds in the near or far dynamic grid, initialises the moby link, sets
 * flag bits on the object and its linked moby, clears the link's state and
 * calls the appear routine.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_199BE8.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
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
    int w08;
    int w0C;
    char pad10[0x1C - 0x10];
    int w1C;
    float f20;
    unsigned char b24;
    unsigned char b25;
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
    char pad68[8];
    int w70;
} Moby;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Link *l, const VEC3 *a, const VEC3 *b, unsigned int fl);
extern int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);
extern int ZillaBotCapacitor_Appear__FP4Moby(Moby *self);
extern float D_L05_00237B20;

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

int ZillaBotCapacitor_Init__FP4Moby(Moby *self)
{
    VEC3 a;
    VEC3 b;
    Link *d = self->link;
    Moby **slot = self->slot;
    Rec34 *rec;
    unsigned int keep;
    unsigned int bits;
    unsigned int bits2;
    unsigned int alt;
    float scale;

    d->b2 = 2;
    d->h0 = 0xFFFF;
    d->owner = self;
    keep = self->flags & 0x1420;
    rec = &self->type->recs[self->b44];
    alt = keep | 1;
    bits = keep | 0x81;
    if (rec->w0C == 0)
        bits = alt;
    if (rec->w10 != 0)
        bits |= 0x100;
    if (rec->w14 != 0)
        bits |= 0x200;
    if (self->type->b4B == 1)
        bits |= 0x800;
    if ((self->flags >> 3) & 1)
        bits |= 0x400;
    bits2 = bits | 0x1000;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&a, &b, self) != 0) {
        spawn(d, &a, &b, bits2, isFar(&a, &b));
    }
    MOBY_InitMobyLink__FP8MobyLinkb(slot, 0);
    self->flags |= 0x30;
    (*slot)->flags |= 0x20;
    scale = D_L05_00237B20;
    self->w70 = 0;
    d->w08 = 0;
    d->w0C = 0;
    d->w1C = 0;
    d->b24 = 0;
    d->b25 = 0;
    d->f20 = scale;
    ZillaBotCapacitor_Appear__FP4Moby(self);
    return 1;
}
