/* MidgeSpawner_Init__FP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a midge spawner moby: installs its effect callback record in the
 * node, resets the node timers, probes two points and spawns the effect with
 * a near or far grid entry. Returns 1. The retail code tests the address of the
 * effect record inside the node, stores the base callback table and then replaces
 * it with the derived one; this source keeps the test and both stores.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1B5230.c
 * (flag word and grid-add shape).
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

typedef struct Obj Obj;

typedef struct {
    int z_00;
    int z_04;
    void *vt_08;
} Eff;

typedef struct {
    unsigned short h_00;
    unsigned char b_02;
    unsigned char far_03;
    Obj *owner_04;
    Eff eff_08;
    char pad_14[4];
    int w_18;
    unsigned char b_1C;
} Node;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern char _vt$14EffectCallback[];
extern char _vt$16MidgeSpawnerPoof[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Obj *o);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->far_03 = idx;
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

int MidgeSpawner_Init__FP4Moby(Obj *self)
{
    Node *n;
    Eff *eff;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;

    n = self->node_58;
    eff = &n->eff_08;
    if (eff != 0) {
        eff->vt_08 = _vt$14EffectCallback;
        eff->z_00 = 0;
        eff->vt_08 = _vt$16MidgeSpawnerPoof;
        eff->z_04 = 0;
    }
    n->b_1C = 0;
    n->w_18 = 0;
    self->b_76 = 0x32;
    self->b_77 = 0x32;
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->owner_04 = self;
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    return 1;
}
