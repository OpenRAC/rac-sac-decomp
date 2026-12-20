/* ArenaWeightDispenser_Init__FP4Moby -- 340 bytes. LEVEL14.REL 0x0DE760 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: code-generation steering (redundant aliases/copies, split
 * expression):: alt = base | 1 / fl = base | 0x81 / if (a_0C == 0) fl =
 * alt; bit =...; flags = fl | 0x1010 (same idiom as the Moved family).
 *
 * Clears the object's link record, builds the grid flag word from its
 * template record, probes its collision box and adds it to the near or far
 * dynamic grid, then marks the object started and returns 1.
 *
 * Adapted from rac-sac-decomp
 * src/levels/03_prison/Arena1Fan_Moved__FP4Moby.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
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

typedef struct {
    int w_00;
    int w_04;
    int w_08;
    Link link_0C;
} Node;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char started_45;
    char pad_46[0x12];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    int w_70;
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

int ArenaWeightDispenser_Init__FP4Moby(Moby *self)
{
    Node *node;
    Link *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int flags;
    int bit;

    node = self->node_58;
    node->w_00 = 0;
    n = &node->link_0C;
    node->w_04 = 0;
    node->w_08 = 0;
    n->owner_04 = self;
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    rec = &self->cfg_40->recs_04[self->idx_44];
    base = self->flags_64 & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->a_0C == 0) {
        fl = alt;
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
    flags = fl | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_04)) {
        spawn(n, &p0, &p1, flags, isFar(&p0, &p1));
    }
    self->w_70 = 0;
    self->started_45 = 1;
    return 1;
}
