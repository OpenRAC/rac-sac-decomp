/* ArenaAmoeboidLM_AddController__FP4Moby -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers an amoeboid moby with the arena enemy controller, stores the
 * controller id in its node, then probes the collision box and adds the node
 * to the near or far dynamic grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Doppleganger_Spawn__FP4Moby.c.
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
} WGNode;

typedef struct {
    char pad_00[0x8];
    WGNode n_08;            /* 0x08..0x1F */
    Moby *m_20;             /* 0x20 */
    char pad_24[0x1C];
    int ctl_40;             /* 0x40 controller id */
    char pad_44[0x58];
    unsigned char f_9C;     /* 0x9C */
    char pad_9D[3];
    int tbl_A0;             /* 0xA0 */
    char pad_A4[0x13C];
    char ctl_data_1E0[4];   /* 0x1E0 */
} ArenaNode;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Moby *nav_54;           /* 0x54 */
    ArenaNode *node_58;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern float D_L03_002D4258[];
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *a, Moby *b, Moby *c, float f, float g);
extern void SetEnemyControllerData__17ArenaMoveAndFightP4MobyUi(void *self, Moby *m, unsigned int v);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, WGNode *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int getFormAttributes(const Moby *moby, int seeThrough)
{
    const Rec *rec = &moby->cfg_40->recs_04[moby->idx_44];
    unsigned int fl = (moby->flags_64 & 0x1420) | 1 | (rec->a_0C != 0 ? 0x80 : 0);

    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (moby->cfg_40->sel_4B == 1) {
        fl |= 0x800;
    }
    if (seeThrough) {
        fl |= 0x400;
    }
    return fl;
}

static __inline__ unsigned int getAttributes(const Moby *moby)
{
    return getFormAttributes(moby, (moby->flags_64 >> 3) & 1);
}

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(WGNode *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void addTransient(WGNode *n, unsigned int fl)
{
    VEC3 p0;
    VEC3 p1;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_10) != 0) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
}

void ArenaAmoeboidLM_AddController__FP4Moby(Moby *self)
{
    ArenaNode *node;

    if (self != 0) {
        node = self->node_58;
        node->ctl_40 = EnemyController_Add__FP4MobyT0P8Navigateff(node->m_20, self, self->nav_54,
                                                                   D_L03_002D4258[node->tbl_A0],
                                                                   D_L03_002D4258[node->tbl_A0]);
        SetEnemyControllerData__17ArenaMoveAndFightP4MobyUi(node->ctl_data_1E0, node->m_20, node->ctl_40);
        addTransient(&node->n_08, getAttributes(self) | 0x10);
        node->f_9C = 1;
    }
}
