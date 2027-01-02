/* PhoneBooth_Init__FP4Moby -- 384 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a phone booth moby: snaps its animation, initialises the linked
 * node, probes two points and spawns the effect with a near or far grid
 * entry, then refreshes the camera matrix and sets the booth state bytes.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_199BE8.c
 * (node setup, flag word and grid-add shape).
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
    unsigned short h_00;
    unsigned char b_02;
    unsigned char far_03;
    Obj *owner_04;
    char pad_08[0x44];
    unsigned char b_4C;
    unsigned char b_4D;
} Node;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[4];
    unsigned int w_6C;
    char pad_70[6];
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void MOBY_SnapMobyAnim__FP4MobyUif(Obj *o, unsigned int a, float t);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Obj *o);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);
extern void PhoneBooth_RefreshCamMat__FP4Moby(Obj *o);
struct MobyType;
extern struct MobyType *MOBY_GetType__FUi(unsigned int t);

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

int PhoneBooth_Init__FP4Moby(Obj *self)
{
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int base;
    unsigned int alt;
    unsigned int mask;
    unsigned int flags;
    int bit;
    int ty;

    n = self->node_58;
    MOBY_SnapMobyAnim__FP4MobyUif(self, 2, 24.0f * (1.0f / 25.0f));
    self->w_6C = 0xFF00FF00;
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->owner_04 = self;
    rec = &self->cfg_40->recs_04[self->idx_44];
    base = self->flags_64 & 0x1420;
    alt = base | 1;
    mask = base | 0x81;
    if (rec->a_0C == 0) {
        mask = alt;
    }
    if (rec->b_10 != 0) {
        mask |= 0x100;
    }
    if (rec->c_14 != 0) {
        mask |= 0x200;
    }
    if (self->cfg_40->sel_4B == 1) {
        mask |= 0x800;
    }
    bit = (self->flags_64 >> 3) & 1;
    if (bit != 0) {
        mask |= 0x400;
    }
    flags = mask | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(n, &p0, &p1, flags, isFar(&p0, &p1));
    }
    PhoneBooth_RefreshCamMat__FP4Moby(self);
    ty = MOBY_GetType__FUi(0xE0A98471) != 0;
    n->b_4C = 0;
    n->b_4D = ty;
    self->b_77 = 0x28;
    return 1;
}
