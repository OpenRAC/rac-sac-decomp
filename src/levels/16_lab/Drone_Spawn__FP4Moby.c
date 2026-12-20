/* Drone_Spawn__FP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a drone moby: registers it with the enemy controller, probes two
 * points from the moby's collision owner and, when found, adds its node to
 * the near or far dynamic grid. Then plays the drone sound.
 *
 * Adapted from rac-sac-decomp nonmatching/levels/Doppleganger_Spawn__FP4Moby.c.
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
    char pad_00[0x38];
    Moby *m_38;
} Navigate;

typedef struct {
    char pad_00[0x54];
    int ctl_54;
    char pad_58[0x28C - 0x58];
    int snd_28C;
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
extern char D_L16_003B96D8[];
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *a, Moby *b, Navigate *c, float f, float g);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const char *h, float a, float b, int c, float d, unsigned char e, int f);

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

static __inline__ unsigned int gridFlags(Moby *m)
{
    Rec *rec = &m->cfg_40->recs_04[m->idx_44];
    unsigned int base = m->flags_64 & 0x1420;
    unsigned int fl;

    fl = (base | 1) | (rec->a_0C != 0 ? 0x80 : 0);
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (m->cfg_40->sel_4B == 1) {
        fl |= 0x800;
    }
    if ((m->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    return fl;
}

void Drone_Spawn__FP4Moby(Moby *self)
{
    Navigate *nav;
    NodeHead *head;
    Node *n;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;

    nav = self->nav_54;
    head = self->node_58;
    head->ctl_54 = EnemyController_Add__FP4MobyT0P8Navigateff(nav->m_38, self, nav, 0.5f, 0.5f);
    n = (Node *)((char *)head + 8);
    fl = gridFlags(self) | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_10) != 0) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    head->snd_28C = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L16_003B96D8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
