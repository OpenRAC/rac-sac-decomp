/* ArenaWeight_Init__FP4Moby -- 412 bytes. LEVEL14.REL 0x0DDD60 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: code-generation steering (redundant aliases/copies, split
 * expression):: alt = base | 1 / fl = base | 0x81 / if (a_0C == 0) fl =
 * alt; fl2 = fl | 0x1010.
 *
 * Initialises the object's grid link, builds its flag word from the model
 * entry, registers its bounds in the near or far dynamic grid, then
 * registers a firecracker effect and sets up the object's spring
 * coefficients.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_195A80.c.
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
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
} Link;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    char pad_00[8];
    float f_08;
    float f_0C;
    float f_10;
    char pad_14[0x14];
    Link link_28;
} Node;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern WorldGrid G_dynaGrid[];
extern int D_L14_002951F0;
extern float D_L14_002951E8[];
extern float D_L14_002951EC[];
extern char D_L14_003DC580[];

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Link *l, VEC3 *a, VEC3 *b, unsigned int fl);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(void *c, float a, float b, float d);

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
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int ArenaWeight_Init__FP4Moby(Moby *self)
{
    Node *n;
    Link *sub;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    n = self->node_58;
    sub = &n->link_28;
    sub->owner_10 = self;
    sub->kind_0E = 2;
    sub->link_14 = 0;
    sub->w_00 = 0;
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
    fl2 = fl | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, sub->owner_10) != 0) {
        spawn(sub, &p0, &p1, fl2, isFar(&p0, &p1));
    }
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(D_L14_002951F0);
    n->f_08 = 2.0f;
    n->f_0C = 0.06666667f;
    n->f_10 = 0.6666667f;
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(D_L14_003DC580, D_L14_002951E8[0], D_L14_002951EC[0], 0.033333335f);
    return 1;
}
