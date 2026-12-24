/* ExplosiveTank_Init__FP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises an explosive tank moby: sets its timers and health, registers
 * its owner in the node, probes two points and spawns the effect with a near
 * or far grid entry.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1B5230.c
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
} Node;

typedef struct {
    float health_00;        /* 0x00 */
    char pad_04[4];
    Node n_08;              /* 0x08 */
    char pad_10[4];
    int w_14;               /* 0x14 */
    int w_18;               /* 0x18 */
    int w_1C;               /* 0x1C */
} TankNode;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45;
    unsigned char z_46;     /* 0x46 */
    char pad_47[0x11];
    TankNode *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char t_76;     /* 0x76 */
    unsigned char t_77;     /* 0x77 */
    char pad_78[0x5];
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int G_levelId;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int a, unsigned int b, int c);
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

int ExplosiveTank_Init__FP4Moby(Obj *self)
{
    TankNode *node;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;

    node = self->node_58;
    self->t_76 = 0x32;
    self->t_77 = 0x32;
    node->health_00 = ENEMYSTATS_GetHealth__FUiUib(0x928FC3D9, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    node->w_14 = 0;
    node->w_18 = 0;
    node->w_1C = 0;
    self->z_46 = 0;
    n = &node->n_08;
    n->owner_04 = self;
    n->b_02 = 2;
    n->h_00 = 0xFFFF;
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_04)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    return 1;
}
