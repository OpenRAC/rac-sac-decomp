/* Doppleganger_Moved__FP4Moby -- 408 bytes. LEVEL19.REL 0x0D9698 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * redundant alias/copy; provenance comment: 'int bit = (flags >> 3) & 1; if
 * (bit != 0)'; 'alt = base | 1' and 'fl2 = fl | 0x10' copies; header
 * 'Adapted from rac-sac-decomp ...Lvl04EggBuildingRubble_Moved... (itself
 * from rac5-sm-decomp ...)'.
 * Without it: removing alt only or fl2 only: 0/2, differs from word 0x32.
 *
 * Validates the moby position, builds a flag word, probes two points with
 * the collision helper, then unlinks the node and spawns it into the
 * dynamic grid with a near or far entry, or just unlinks it when the probe
 * fails.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/Lvl04EggBuildingRubble_Moved__FP4Moby.c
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
    char pad_18[0xAC];
} Node;

typedef struct {
    char pad_00[8];
    Node node_08;
} Holder;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    void *nav_54;
    Holder *holder_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, Vec4 *pos, unsigned char *moved, unsigned int flags);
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

void Doppleganger_Moved__FP4Moby(Obj *o)
{
    Holder *h;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;
    unsigned int base;
    unsigned int alt;
    unsigned int fl2;

    h = o->holder_58;
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(o->nav_54, &o->pos_30, 0, 4);
    n = &h->node_08;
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
