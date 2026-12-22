/* ArenaReaperBeast_Moved__FP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the enemy on the navigation mesh after a move, then links it again into
 * the dynamic world grid with its new collision box, or takes it out when it
 * has no box.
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
    const struct Moby *moby_10;
    struct Node **prev_14;
} Node;

typedef struct {
    char pad_00[8];
    Node node_04;                           /* 0x08 */
    char pad_20[0x64];
    unsigned char solid;                    /* 0x84 */
} State;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;                            /* 0x30 */
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    void *navigate_54;                      /* 0x54 */
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *navigate, Vec4 *pos, unsigned char *moved, unsigned int tries);
extern char G_dynaGrid[];
struct Moby;
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const struct Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(char *grid, Node *link, Vec4 *a, Vec4 *b, unsigned int attr);

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev_14 != 0) {
        *n->prev_14 = n->next_00;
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
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(G_dynaGrid + idx * 0x68, n, a, b, fl);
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

void ArenaReaperBeast_Moved__FP4Moby(Obj *o)
{
    State *state;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int attr;
    unsigned int base;
    unsigned int alt;
    int bit;

    state = o->state_58;
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(o->navigate_54, &o->pos_30, 0, 4);
    if (state->solid == 0) return;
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
    n = &state->node_04;
    attr = fl | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->moby_10)) {
        spawn(n, &p0, &p1, attr, isFar(&p0, &p1));
    } else {
        unlinkNode(n);
    }
}
