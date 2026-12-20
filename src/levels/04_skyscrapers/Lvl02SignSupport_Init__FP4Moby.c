/* Lvl02SignSupport_Init__FP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the object's link record, builds the grid flag word from its
 * template record, probes its collision box and adds it to the near or far
 * dynamic grid, then sets the object's flag and colour words and returns 1.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1Fan_Moved__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC3;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x43];
    unsigned char sel_4B;
} Cfg;

typedef struct Moby Moby;

typedef struct {
    unsigned short h_00;
    unsigned char b_02;
    unsigned char far_03;
    Moby *owner_04;
} Link;


struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Link *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[4];
    unsigned int color_6C;
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Link *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

static __inline__ void spawn(Link *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->far_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

int Lvl02SignSupport_Init__FP4Moby(Moby *self)
{
    Link *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    int bit;

    n = self->node_58;
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->owner_04 = self;
    rec = &self->cfg_40->recs_04[self->idx_44];
    fl = (self->flags_64 & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl |= 0x80;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (self->cfg_40->sel_4B == 1) {
        fl |= 0x800;
    }
    bit = (self->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    self->flags_64 |= 0x10;
    self->color_6C = 0xFF22FF22;
    return 1;
}
