/* Doppleganger_Spawn__FP4Moby -- 324 bytes. LEVEL19.REL 0x0D63F0 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * redundant alias/copy; comment says code was 'written from the listing':
 * 'alt = base | 1;' and 'fl2 = fl | 0x10;' locals; header lines 'Adapted
 * from rac-sac-decomp ...Lvl07PileOfLucre_Init...; the controller
 * registration is written from the listing.'.
 * Without it: removing alt only or fl2 only: 0/2, differs from word 0x4E.
 *
 * Spawns a doppleganger moby: registers it with the enemy controller,
 * probes two points from the moby's collision owner and, when found, adds
 * its node to the near or far dynamic grid.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/Lvl07PileOfLucre_Init__FP4Moby.c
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

typedef struct Navigate {
    char pad_00[0x34];
    Moby *m_34;
} Navigate;

typedef struct {
    char pad_00[0x3C];
    unsigned char b_3C;
} NodeHead;

typedef struct Node {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Navigate *nav_54;
    NodeHead *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern WorldGrid G_dynaGrid[];
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *a, Moby *b, Navigate *c, float f, float g);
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

void Doppleganger_Spawn__FP4Moby(Moby *self)
{
    Navigate *nav;
    NodeHead *head;
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    nav = self->nav_54;
    head = self->node_58;
    n = (Node *)((char *)head + 8);
    head->b_3C = EnemyController_Add__FP4MobyT0P8Navigateff(nav->m_34, self, nav, 0.5f, 0.5f);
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
}
