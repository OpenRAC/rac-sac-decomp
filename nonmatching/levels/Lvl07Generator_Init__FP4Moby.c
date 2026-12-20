/* Lvl07Generator_Init__FP4Moby -- 420 bytes. LEVEL20.REL 0x0D8C58 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias or copy:: 'alt = keep | 1; bits = keep |
 * 0x81; if (rec->w0C == 0) bits = alt;' plus bits2 copy, same family as the
 * Moved sources. Without it: first difference at body byte 0x5A, 21 words
 * differ (0/2 placements).
 *
 * Initialises the object's grid link, builds its flag word, registers its
 * bounds in the near or far dynamic grid, then clears the link's data words
 * and sets the object's mode, colour and flags.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/16_multiplayer_01/LEVEL_16_159D18.c.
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
    int w08[5];
    char pad1C[0x3C - 0x1C];
    float f3C;
    unsigned char b40;
} Link;

typedef struct Moby {
    char pad00[0x40];
    Type *type;
    unsigned char b44;
    char pad45[0x54 - 0x45];
    void *slot;
    Link *link;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[4];
    unsigned int color6C;
    char pad70[6];
    unsigned char b76;
} Moby;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Link *l, const VEC3 *a, const VEC3 *b, unsigned int fl);
extern int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);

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

int Lvl07Generator_Init__FP4Moby(Moby *self)
{
    VEC3 a;
    VEC3 b;
    Link *d = self->link;
    Rec34 *rec;
    unsigned int keep;
    unsigned int bits;
    unsigned int bits2;
    unsigned int alt;
    unsigned int i;

    if (MOBY_InitMobyLink__FP8MobyLinkb(self->slot, 0) == 0) {
        return 0;
    }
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
    for (i = 0; i < 5; i++) {
        d->w08[i] = 0;
    }
    self->b76 = 0x14;
    d->b40 = 0;
    self->color6C = 0xFF222222;
    self->flags |= 0x40;
    d->f3C = 1.0f;
    return 1;
}
