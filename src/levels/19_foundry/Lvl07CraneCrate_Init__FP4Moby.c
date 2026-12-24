/* Lvl07CraneCrate_Init__FP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 0 when the crate's link is not set up; otherwise initialises its link node, builds
 * the grid flag word and registers its collision box in the near or far dynamic grid.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_15F5D0.c.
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

struct Moby;

typedef struct {
    int w_00;
    int w_04;
    int w_08;
} Link;

typedef struct Node {
    int w_00;
    char pad_04[0xA];
    unsigned char b_0E;
    unsigned char far_0F;
    struct Moby *moby_10;
    int w_14;
    int w_18;
    float f_1C;
} Node;

typedef struct Moby {
    char pad_00[0x34];
    float f_34;
    char pad_38[8];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Link *link_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(Node *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int Lvl07CraneCrate_Init__FP4Moby(Moby *self)
{
    Node *n;
    Link *link;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;

    link = self->link_54;
    n = self->node_58;
    if (link->w_04 == 0 || link->w_08 == 0) {
        return 0;
    }
    n->moby_10 = self;
    n->b_0E = 2;
    n->w_14 = 0;
    n->w_00 = 0;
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
    if ((self->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    self->b_76 = 0x3C;
    self->b_77 = 0x3C;
    n->w_18 = 0;
    n->f_1C = self->f_34;
    return 1;
}
