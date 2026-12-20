/* ExpatGondola_Moved__FP4Moby -- 408 bytes. LEVEL11.REL 0x0D3B90 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * code-generation steering: redundant aliases and split expression: `bit`
 * copy; `alt = base|1; fl = base|0x81; if (a_0C==0) fl = alt;`; `fl2 =
 * fl|0x10`.
 * Without it: Natural form of the flag block mismatches in the same way as
 * Rubble_Moved (49 words with the plain form, 13 with the helper form).
 *
 * If the node has an owner moby, checks it against the enemy bounds, then
 * builds a flag word, probes the collision box and re-adds the node to the
 * dynamic grid with a near or far entry, or unlinks it on failure.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/Lvl04EggBuildingRubble_Moved__FP4Moby.c.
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

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    void *arg_10;
    struct Link *prev_14;
} Link;

typedef struct {
    char pad_00[8];
    Link link_08;
    char pad_20[0xF0 - 0x20];
    void *owner_F0;
} Node;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern void Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(void *m, Vec4 *pos, int flag);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, void *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(Entry *e, Link *n,
    Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ void unlinkNode(Link *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

static __inline__ void spawn(Link *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    unlinkNode(n);
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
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

void ExpatGondola_Moved__FP4Moby(Obj *o)
{
    Node *n;
    Link *link;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;
    unsigned int base;
    unsigned int alt;
    unsigned int fl2;

    n = o->node_58;
    if (n->owner_F0 != 0) {
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(n->owner_F0, &o->pos_30, 1);
    }
    link = &n->link_08;
    rec = &o->cfg_40->recs_04[o->idx_44];
    base = o->flags_64 & 0x1420;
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
    if (o->cfg_40->sel_4B == 1) {
        fl |= 0x800;
    }
    bit = (o->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    fl2 = fl | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, link->arg_10)) {
        spawn(link, &p0, &p1, fl2, isFar(&p0, &p1));
    } else {
        unlinkNode(link);
    }
}
