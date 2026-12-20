/* Lvl04EggBuildingRubble_TurnOnCollision__FP4Moby -- 308 bytes. LEVEL10.REL 0x0F5698 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * code-generation steering: redundant aliases and split expression: `alt =
 * base|1; fl = base|0x81; if (a_0C==0) fl = alt;` and `fl2 = fl | 0x10`.
 * Without it: Same as Rubble_Moved: a natural form of the base|0x81 /
 * base|1 select and the fl|0x10 split mismatches. In this function the
 * first difference is at the stores to the node.
 *
 * Initialises the object's attached node, builds its flag word from the
 * model entry, probes two points and, when a collision box is found,
 * registers the node with the near or far dynamic grid entry.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_1A3590.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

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
    int w_00;                 /* 0x00 */
    char pad_04[0xA];         /* 0x04 */
    unsigned char kind_0E;    /* 0x0E */
    unsigned char far_0F;     /* 0x0F */
    Moby *owner_10;           /* 0x10 */
    struct Node *link_14;     /* 0x14 */
    unsigned char flag_18;    /* 0x18 */
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;              /* 0x40 */
    unsigned char idx_44;     /* 0x44 */
    char pad_45[0x13];
    Node *node_58;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags_64;    /* 0x64 */
};

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);

static __inline__ void insertProxy(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void Lvl04EggBuildingRubble_TurnOnCollision__FP4Moby(Moby *self)
{
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    n = self->node_58;
    n->flag_18 = 1;
    n->kind_0E = 2;
    n->owner_10 = self;
    n->link_14 = 0;
    n->w_00 = 0;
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
    if ((self->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        insertProxy(n, &p0, &p1, fl2, isFar(&p0, &p1));
    }
}
