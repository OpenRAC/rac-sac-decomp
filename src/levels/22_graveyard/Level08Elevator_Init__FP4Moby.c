/* Level08Elevator_Init__FP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the object's link blocks and attached node, builds its flag word
 * from the model entry, probes two points and registers the node with the
 * near or far dynamic grid entry.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1B5230.c.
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
    char pad_18[4];
    unsigned char flag_1C;    /* 0x1C */
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;              /* 0x40 */
    unsigned char idx_44;     /* 0x44 */
    char pad_45[1];
    unsigned char b_46;       /* 0x46 */
    char pad_47[0xD];
    char *links_54;           /* 0x54 */
    Node *node_58;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags_64;    /* 0x64 */
};

extern WorldGrid G_dynaGrid[];
extern void MOBY_InitMobyLink__FP8MobyLinkb(char *l, int b);
extern void MOBY_InitTriggerLink__FP11TriggerLink(char *l);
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

int Level08Elevator_Init__FP4Moby(Moby *self)
{
    char *links;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;

    links = self->links_54;
    n = self->node_58;
    MOBY_InitMobyLink__FP8MobyLinkb(links, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(links + 4);
    MOBY_InitTriggerLink__FP11TriggerLink(links + 8);
    self->b_46 = 0;
    n->flag_1C = 1;
    n->kind_0E = 2;
    n->owner_10 = self;
    n->link_14 = 0;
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
    bit = (self->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self)) {
        insertProxy(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    return 1;
}
