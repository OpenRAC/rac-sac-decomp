/* Siren_Init__FP4Moby -- 436 bytes. LEVEL4.REL 0x11A628 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: split/disguised expression with steering locals: alt = f |
 * 1; fl = f | 0x81; if (a_0C == 0) fl = alt;... opt = fl | 0x10;. Without
 * it: first difference at body byte 0x40, where two temporaries swap
 * registers for about 22 words.
 *
 * Prepares the object's grid node, builds its option word from the record
 * and the object flags, and when the collision box exists adds the node to
 * the near or far dynamic grid; then records whether the object's direction
 * vector is of unit length.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1B5670.c.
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
    float x;
    float y;
    float z;
} Vec3;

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

struct Obj {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[0x14];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern Grid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Obj *o);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(Grid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);

static __inline__ int isUnit(const Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    return __builtin_fabsf(len - 1.0f) <= 0.00001f;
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

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->b_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int Siren_Init__FP4Moby(Obj *o)
{
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;
    unsigned int alt;
    unsigned int opt;
    unsigned int f;

    n = o->node_58;
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->o_04 = o;
    rec = &o->cfg_40->recs_04[o->idx_44];
    f = o->flags_64 & 0x1420;
    alt = f | 1;
    fl = f | 0x81;
    if (rec->a_0C == 0) {
        fl = alt;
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
    bit = (o->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    opt = fl | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, o)) {
        spawn(n, &p0, &p1, opt, isFar(&p0, &p1));
    }
    o->b_76 = 0x2D;
    o->flags_64 = (o->flags_64 & 0xFF7FFFFF) | ((isUnit(&o->dir_20) ^ 1) << 23);
    return 1;
}
