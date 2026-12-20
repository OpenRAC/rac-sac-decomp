/* OperaShared_SpawnInWave__FP4Moby -- 444 bytes. LEVEL18.REL 0x0F23D8 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias/copy (alt = base | 1 then fl = alt):: alt
 * = base | 1; fl = base | 0x81; if (rec->a_0C == 0) fl = alt;. Without it:
 * flag word register allocation, movn vs movz (same class as the others).
 *
 * Initialises the moby's attached node, builds its flag word, probes two
 * points and, when found, adds the node to the near or far dynamic grid,
 * then registers the moby with the enemy or collision controller and
 * notifies the opera controller.
 *
 * Adapted from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1C5B90.c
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
    char pad_00[0x30];
    int f_30;
} NavInfo;

typedef struct {
    char pad_00[0x40];
    NavInfo *f_40;
} Navigate;

typedef struct Node {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
} Node;

typedef struct {
    char pad_00[8];
    Node node_08;              /* 0x08 */
    char pad_20[4];
    Navigate *nav_24;          /* 0x24 */
    Navigate *nav_28;          /* 0x28 */
    char pad_2C[4];
    int idx_30;                /* 0x30 */
} Head;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Head *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern WorldGrid G_dynaGrid[];
extern char D_L18_0024D948[];
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Navigate *a, Moby *b, Navigate *c, float f, float g);
extern int CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(Navigate *a, Moby *b, Navigate *c, const char *vt);
extern void OperaController_NotifyEnemySpawned__FP4Moby(Moby *m);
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

void OperaShared_SpawnInWave__FP4Moby(Moby *self)
{
    Head *head;
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    head = self->node_58;
    n = &head->node_08;
    n->kind_0E = 2;
    n->owner_10 = self;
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
    fl2 = fl | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_10) != 0) {
        spawn(n, &p0, &p1, fl2, isFar(&p0, &p1));
    }
    if (head->nav_28->f_40->f_30 == 0xDF700B4) {
        head->idx_30 = EnemyController_Add__FP4MobyT0P8Navigateff(head->nav_28, self, head->nav_24, 1.0f, 2.0f);
        if (head->idx_30 != 0xFF) {
            OperaController_NotifyEnemySpawned__FP4Moby(self);
        }
    } else {
        head->idx_30 = CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(head->nav_28, self, head->nav_24, D_L18_0024D948);
        if (head->idx_30 != 0xFF) {
            OperaController_NotifyEnemySpawned__FP4Moby(self);
        }
    }
}
