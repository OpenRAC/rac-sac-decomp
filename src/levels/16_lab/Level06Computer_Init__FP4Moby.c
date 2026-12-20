/* Level06Computer_Init__FP4Moby -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the computer's link node, builds its grid flag word, registers its
 * collision box in the near or far dynamic grid and resets the node and two globals.
 *
 * Adapted from rac5-sm-decomp src/levels/24_treehouse/LEVEL_24_1995C0.c.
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

typedef struct Node {
    unsigned short h_00;
    unsigned char b_02;
    unsigned char far_03;
    struct Moby *moby_04;
    int w_08;
    int w_0C;
    int w_10;
} Node;

typedef struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char b_45;
    char pad_46[0x12];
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
extern struct Moby *D_L16_00276D44;
extern char aCuffLinkBombsAttached[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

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
    n->far_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ unsigned int gridFlags(Moby *m)
{
    Rec *rec = &m->cfg_40->recs_04[m->idx_44];
    unsigned int base = m->flags_64 & 0x1420;
    unsigned int fl;

    fl = (base | 1) | (rec->a_0C != 0 ? 0x80 : 0);
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (m->cfg_40->sel_4B == 1) {
        fl |= 0x800;
    }
    if ((m->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    return fl;
}

int Level06Computer_Init__FP4Moby(Moby *self)
{
    Node *n;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;

    self->b_77 = 0x23;
    self->b_76 = 0x23;
    n = self->node_58;
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->moby_04 = self;
    fl = gridFlags(self) | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    n->w_08 = 0;
    n->w_0C = 0;
    n->w_10 = 0;
    self->b_45 = 0;
    D_L16_00276D44 = self;
    aCuffLinkBombsAttached[0] = 0;
    aCuffLinkBombsAttached[1] = 0;
    aCuffLinkBombsAttached[2] = 0;
    return 1;
}
