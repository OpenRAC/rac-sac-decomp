/* BoltThief_Spawn__FP4Moby -- 432 bytes. LEVEL16.REL 0x0CBC48 (3 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias / split expression steering:: same
 * 'alt'/'fl2' aliases as BoltThief_Moved. Without it: LEVEL29.REL 0x0C58F8
 * DIFF 432: first difference at body byte 0x40, object.text 428 bytes vs
 * 432.
 *
 * Spawns a bolt thief: when its kind is 3 it activates its fall state (and
 * starts the fall if the navigation object asks for it); otherwise it
 * registers with the enemy controller, probes two points from the moby's
 * collision owner, adds its node to the near or far dynamic grid and
 * activates the matching state.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/Doppleganger_Spawn__FP4Moby.c.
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
    char pad_38[0x34];
    int fall_6C;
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
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char kind_45;
    char pad_46[0xE];
    Navigate *nav_54;
    char *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern WorldGrid G_dynaGrid[];
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *a, Moby *b, Navigate *c, float f, float g);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);
extern void BoltThief_StartFall__FP4Moby(Moby *self);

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

void BoltThief_Spawn__FP4Moby(Moby *self)
{
    Navigate *nav;
    char *head;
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
    if (self->kind_45 == 3) {
        SetActiveState__12StateMachineP5State(head + 0xD0, head + 0x20C);
        if (nav->fall_6C != 0) {
            BoltThief_StartFall__FP4Moby(self);
        }
        return;
    }
    n = (Node *)(head + 8);
    *(unsigned char *)(head + 0x3C) = EnemyController_Add__FP4MobyT0P8Navigateff(nav->m_34, self, nav, 0.75f, 0.75f);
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
    if (self->kind_45 == 4) {
        SetActiveState__12StateMachineP5State(head + 0xD0, head + 0x330);
    } else {
        SetActiveState__12StateMachineP5State(head + 0xD0, head + 0xE4);
    }
}
