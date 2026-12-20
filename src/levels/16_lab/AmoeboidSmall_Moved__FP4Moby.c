/* AmoeboidSmall_Moved__FP4Moby -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Snaps the moby to a valid navigation position, then rebuilds its grid
 * flag word and re-links its node into the dynamic grid (near or far
 * entry), or unlinks it when the collision probe fails.
 *
 * Adapted from rac-sac-decomp nonmatching/levels/Lvl04EggBuildingRubble_Moved__FP4Moby.c.
 * Adapted from rac-sac-decomp nonmatching/levels/ArenaAmoeboidSmall_Moved__FP4Moby.c.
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
    char pad_20[0x37];
    unsigned char flag_57;
    char pad_58[0xC];
    unsigned char flag_64;
} Parent;

typedef struct {
    char pad_00[0x45];
    unsigned char mode_45;
} NavInfo;

typedef struct {
    char pad_00[0x48];
    NavInfo *info_48;
} Nav;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x0D];
    Nav *nav_54;
    Parent *par_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(Nav *nav, Vec4 *pos, unsigned char *flag, unsigned int n);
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

static __inline__ unsigned int gridFlags(Obj *m)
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

void AmoeboidSmall_Moved__FP4Moby(Obj *o)
{
    Node *n;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;

    Parent *par;
    unsigned int navFlags;
    Nav *nav;

    par = o->par_58;
    nav = o->nav_54;
    navFlags = 4;
    if (par->flag_64 == 0 || (nav->info_48 != 0 && nav->info_48->mode_45 != 0)) {
        navFlags = 5;
    }
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &o->pos_30, 0, navFlags);
    if (par->flag_57 != 0) {
        n = &par->node_08;
        fl = gridFlags(o) | 0x10;
        if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->arg_10)) {
            spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
        } else {
            unlinkNode(n);
        }
    }
}
