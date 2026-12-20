/* RatchetShip_Init__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19F7C0.c.
 *
 * When the level has to have been seen first and has not been, fails with -1.
 * Otherwise restarts the object's animation, prepares its grid node, builds
 * the option word from the record and the object flags, adds the node to the
 * near or far dynamic grid and sets the object's timers and display state.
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
    unsigned char b_03;
    Obj *o_04;
} Node;

typedef struct {
    unsigned char b_00;
} Hdr;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char state_45;
    char pad_46[0xE];
    Hdr *hdr_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xC];
    unsigned short h_74;
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern unsigned int G_levelId;
extern Grid G_dynaGrid[];
extern int GLOBALVARS_HasLevelBeenSeen__FUi(unsigned int id);
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Obj *o, unsigned int n);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Obj *o);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(Grid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->b_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int RatchetShip_Init__FP4Moby(Obj *o)
{
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int f;

    n = o->node_58;
    if (o->hdr_54->b_00 != 0) {
        if (GLOBALVARS_HasLevelBeenSeen__FUi(G_levelId + 1) == 0)
            return -1;
    }
    MOBY_SnapMobyAnimRandStart__FP4MobyUi(o, 0);
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->o_04 = o;
    rec = &o->cfg_40->recs_04[o->idx_44];
    f = o->flags_64 & 0x1420;
    fl = f | 1;
    if (rec->a_0C != 0) {
        fl = f | 0x81;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (o->cfg_40->sel_4B == 1) {
        fl |= 0x800;
    }
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, o)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    o->b_76 = o->b_77 = 0x32;
    o->flags_64 |= 0x1000000;
    o->h_74 = 0x41;
    if (o->state_45 == 1) {
        o->h_74 |= 0x80;
    } else {
        o->h_74 |= 0x20;
    }
    o->flags_64 |= 0x800;
    return 1;
}
