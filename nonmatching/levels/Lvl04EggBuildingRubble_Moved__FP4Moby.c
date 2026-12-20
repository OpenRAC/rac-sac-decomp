/* Lvl04EggBuildingRubble_Moved__FP4Moby -- 384 bytes. LEVEL10.REL 0x0F5870 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * code-generation steering: redundant aliases and split expression: locals
 * `bit` (x>>3)&1, `fl2 = fl | 0x10`, and `base`/`alt`: alt=base|1;
 * fl=base|0x81; if (a_0C==0) fl=alt;. The same block is in TurnOnCollision,
 * ExpatGondola_Moved, HenchbotGondola_Moved, JackOfAllTrades_Activate,
 * PistonBoss_Moved and PistonGrunt_Moved. None of these aliases occurs on
 * origin/main..
 * Without it: Natural form ((flags&0x1420)|1 then |=0x80; flag block in an
 * inline gridFlags() returning fl, call site `gridFlags(o)|0x10`): 13 words
 * differ. Retail evaluates base|0x81 first into v0 and base|1 into the base
 * register, then selects with movz. Mine emits base|1 first with swapped
 * registers, and the rec/cfg temporaries are in different registers (first
 * difference at body byte 0x26). A `base` local with a ternary or if/else
 * gives the same 13 words. Dropping `fl2` and passing `fl|0x10` to spawn()
 * fails. Dropping `alt` alone fails (13 words).
 *
 * Builds a flag word for a moved rubble node, probes two points with the
 * collision helper, then unlinks the node and spawns it into the dynamic
 * grid with a near or far entry, or unlinks it when the probe fails.
 *
 * Adapted from rac5-sm-decomp src/levels/06_challax/LEVEL_06_16E480.c.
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

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    void *arg_10;
    struct Node *prev_14;
    unsigned char flag_18;
    char pad_19[0xAB];
} Node;

typedef struct {
    char pad_00[0x40];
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
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, void *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(Entry *e, Node *n,
    Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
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

void Lvl04EggBuildingRubble_Moved__FP4Moby(Obj *o)
{
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;
    unsigned int base;
    unsigned int alt;
    unsigned int fl2;

    n = o->node_58;
    if (n->flag_18 != 0) {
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
        if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->arg_10)) {
            spawn(n, &p0, &p1, fl2, isFar(&p0, &p1));
        } else {
            unlinkNode(n);
        }
    }
}
