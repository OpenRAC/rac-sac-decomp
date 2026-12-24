/* IMSporeFakeMoby_Init__FP4Moby -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the moby's attached node (kind 2, owner back-reference, sound
 * handle), builds the grid flag word, probes two points and, when found, adds
 * the node to the near or far dynamic grid. Always returns 1.
 *
 * Adapted from rac-sac-decomp src/levels/19_foundry/Lvl07PileOfLucre_Init__FP4Moby.c.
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

typedef struct Node {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
} Node;

typedef struct {
    float health_00;
    char pad_04[4];
    Node node_08;
} Outer;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char mode_45;
    char pad_46[0x12];
    Outer *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char t_76;
    unsigned char t_77;
};

extern int G_levelId;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int a, unsigned int b, int c);
extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(Node *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int IMSporeFakeMoby_Init__FP4Moby(Moby *self)
{
    Outer *o;
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    o = self->node_58;
    self->t_76 = 0x1E;
    self->t_77 = 0x1E;
    n = &o->node_08;
    o->health_00 = ENEMYSTATS_GetHealth__FUiUib(0x6FE027BD, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    n->owner_10 = self;
    n->kind_0E = 2;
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_10) != 0) {
        spawn(n, &p0, &p1, fl2, isFar(&p0, &p1));
    }
    return 1;
}
