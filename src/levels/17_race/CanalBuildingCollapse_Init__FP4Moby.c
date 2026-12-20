/* CanalBuildingCollapse_Init__FP4Moby -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the moby's attached node (kind 2, owner back-reference, cleared
 * links), builds the grid flag word, probes two points and, when found, adds
 * the node to the near or far dynamic grid. Then sets the moby's 0x20 flag and
 * hides its linked object when one is present. Always returns 1.
 *
 * Adapted from rac-sac-decomp nonmatching/levels/Lvl07PileOfLucre_Init__FP4Moby.c.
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

typedef struct Node {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
    int w_18;
    int w_1C;
    int w_20;
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[7];
    void *obj_4C;
    char pad_50[8];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int flag);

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
    return fl;
}

int CanalBuildingCollapse_Init__FP4Moby(Moby *self)
{
    Node *n;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;

    n = self->node_58;
    n->kind_0E = 2;
    n->owner_10 = self;
    n->link_14 = 0;
    n->w_00 = 0;
    fl = gridFlags(self) | 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    n->w_18 = 0;
    n->w_1C = 0;
    n->w_20 = 0;
    self->flags_64 |= 0x20;
    if (self->obj_4C != 0) {
        SetVisible__6ApeObjbT1(self->obj_4C, 0, 0);
    }
    return 1;
}
