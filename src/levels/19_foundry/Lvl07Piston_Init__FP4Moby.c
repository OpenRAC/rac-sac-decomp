/* Lvl07Piston_Init__FP4Moby -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises a piston moby: copies its start position into the node, picks
 * its motion parameters from the navigation record, builds the collision
 * flag word, probes two points and adds the node to the near or far grid.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_194488.c.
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
    char pad_00[0xC];
    float f_0C;
    float f_10;
    float f_14;
} Nav;

typedef struct Node {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
    float f_18;
    float f_1C;
    int snd_20;
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x34];
    float f_34;
    char pad_38[8];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char b_45;
    char pad_46[0xE];
    Nav *nav_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float f_70;
    char pad_74[2];
    unsigned char b_76;
    unsigned char b_77;
};

extern WorldGrid G_dynaGrid[];
extern int G_invalidSoundHandle;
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

int Lvl07Piston_Init__FP4Moby(Moby *self)
{
    Node *n;
    Nav *nav;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int base;

    self->b_76 = 0x3C;
    self->b_77 = 0x3C;
    n = self->node_58;
    nav = self->nav_54;
    n->f_1C = self->f_34;
    if (nav->f_10 != 0.0f) {
        self->b_45 = 0;
        self->f_34 = self->f_34 - nav->f_10;
        n->f_18 = 0.0f;
        self->f_70 = 0.0f;
    } else {
        self->b_45 = 5;
        n->f_18 = nav->f_14;
        self->f_70 = nav->f_0C;
    }
    n->snd_20 = G_invalidSoundHandle;
    n->kind_0E = 2;
    n->owner_10 = self;
    n->link_14 = 0;
    n->w_00 = 0;
    rec = &self->cfg_40->recs_04[self->idx_44];
    base = self->flags_64 & 0x1420;
    fl = base | 1;
    if (rec->a_0C != 0) {
        fl = base | 0x81;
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    return 1;
}
