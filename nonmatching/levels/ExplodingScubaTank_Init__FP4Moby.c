/* ExplodingScubaTank_Init__FP4Moby -- 348 bytes. LEVEL29.REL 0x0DFBE0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x14; 11 of 87 words differ. The compiled
 * body is 352 bytes.
 * Body in the middle matches. At the entry retail loads the node pointer
 * before testing the extension word and fills the branch delay slot with
 * the zero return value, while the compiled code puts the return value in a
 * different register and loads the node after the branch. Near the end, the
 * compiled code sets the return constant before the flag update, where
 * retail sets it after the flag update. Mismatch class: instruction
 * scheduling and register allocation of the return value.
 *
 * Initialises an exploding scuba tank object: sets up its node, builds a
 * flag word from the model entry, probes its collision box, registers the
 * node in the near or far dynamic grid, then marks the object and returns 1
 * (or 0 when the extension data's first word is zero).
 *
 * Reopen with an early return for the zero extension word (return 0 right
 * away, return 1 at the end) and no pre-set result variable, keeping the
 * node read ahead of that test as in retail. The attempt already reads the
 * node first, so the early return is the part still to vary.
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
    unsigned short h_00;
    unsigned char b_02;
    unsigned char b_03;
    Moby *o_04;
} Node;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    int *ext_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xF];
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridIntersectResult WorldGridIntersectResult;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);

static __inline__ void insertProxy(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->b_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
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

int ExplodingScubaTank_Init__FP4Moby(Moby *self)
{
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int base;
    unsigned int alt;
    unsigned int opt;

    int *ext;
    int ret;

    n = self->node_58;
    ext = self->ext_54;
    ret = 0;
    if (*ext != 0) {
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->o_04 = self;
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
    opt = fl | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self)) {
        insertProxy(n, &p0, &p1, opt, isFar(&p0, &p1));
    }
    self->b_77 = 0x3C;
    self->flags_64 |= 0x10;
    ret = 1;
    }
    return ret;
}
