/* JackOfAllTrades_Activate__FP4Moby -- 344 bytes. LEVEL11.REL 0x0EF950 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * code-generation steering: redundant aliases: `alt = base|1; fl =
 * base|0x81; if (a_0C==0) fl = alt;` and `opt = fl|0x10`.
 *
 * Marks the object active, builds the flag word for its attached node from
 * the model entry, probes the collision box of the node's owner, registers
 * the node with the near or far dynamic grid entry and refreshes the boss
 * bar.
 *
 * Adapted from rac5-sm-decomp src/levels/06_challax/LEVEL_06_17DE30.c.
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

typedef struct {
    char pad_00[0xF];
    unsigned char far_0F;     /* 0x0F */
    Moby *owner_10;           /* 0x10 */
} Sub;

typedef struct {
    float f_00;
    char pad_04[4];
    Sub sub_08;
} Node;

typedef struct {
    char pad_00[0x60];
    float f_60;
} Ext;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;              /* 0x40 */
    unsigned char idx_44;     /* 0x44 */
    unsigned char b_45;       /* 0x45 */
    char pad_46[0xE];
    Ext *ext_54;              /* 0x54 */
    Node *node_58;            /* 0x58 */
    char pad_5C[8];
    int flags_64;             /* 0x64 */
};

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Sub *n, const Vec4 *a, const Vec4 *b, unsigned int fl);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int id, float a, float b, unsigned char c);

static __inline__ void insertProxy(Sub *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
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

void JackOfAllTrades_Activate__FP4Moby(Moby *self)
{
    Node *n;
    Ext *ext;
    Sub *sub;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int base;
    unsigned int alt;
    unsigned int opt;

    self->b_45 = 1;
    self->flags_64 &= ~0x20;
    n = self->node_58;
    ext = self->ext_54;
    rec = &self->cfg_40->recs_04[self->idx_44];
    base = self->flags_64 & 0x1400;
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
    if (((unsigned int)self->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    opt = fl | 0x10;
    sub = &n->sub_08;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, sub->owner_10)) {
        insertProxy(sub, &p0, &p1, opt, isFar(&p0, &p1));
    }
    HUDBOSSBAR_Refresh__FUiffUc(0x1773, ext->f_60, n->f_00, 0x5A);
}
