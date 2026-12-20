/* ArenaAmoeboidSmall_Moved__FP4Moby -- 416 bytes. LEVEL3.REL 0x0C25D0 (5 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: code-generation steering (redundant aliases/copies, split
 * expression):: 'alt = base | 1; fl = base | 0x81; if (a_0C == 0) fl =
 * alt;', 'bit = (flags >> 3) & 1; if (bit != 0)', 'fl2 = fl | 0x10;' (alt,
 * bit, fl2 are copies used once). Not on origin/main (the idiom appears in
 * 61 sources of the branch). Without it: LEVEL3.REL 0x0C25D0 DIFF 416:
 * first difference at body byte 0x34, 59 word(s) differ; object.text is 412
 * bytes, the body is 416.
 *
 * Snaps the moby to a valid navigation position, then rebuilds its grid
 * flag word and re-links its node into the dynamic grid (near or far
 * entry), or unlinks it when the collision probe fails.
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

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    void *arg_10;
    struct Node *prev_14;
} Node;

typedef struct {
    char pad_00[8];
    Node node_08;
    char pad_1C[0x27];
    unsigned char flag_47;
} Parent;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x0D];
    void *nav_54;
    Parent *par_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, Vec4 *pos, unsigned char *flag, unsigned int n);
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

void ArenaAmoeboidSmall_Moved__FP4Moby(Obj *o)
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

    Parent *par;
    par = o->par_58;
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(o->nav_54, &o->pos_30, 0, 4);
    if (par->flag_47 != 0) {
        n = &par->node_08;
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
