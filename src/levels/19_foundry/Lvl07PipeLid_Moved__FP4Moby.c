/* Lvl07PipeLid_Moved__FP4Moby -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Re-inserts the moby's collision proxy into the dynamic world grid after it
 * moves, choosing the grid by the size of its collision box.
 *
 * LEVEL_03:0x196CC0 -- builds a flag word for the linked node, probes two points, then unlinks the node and spawns it with a near or far table entry.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_196CC0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC3;

typedef struct {
    char pad_00[0xC];
    int a_0C;           /* 0x0C */
    int b_10;           /* 0x10 */
    int c_14;           /* 0x14 */
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;       /* 0x04 */
    char pad_08[0x43];
    unsigned char sel_4B; /* 0x4B */
} Cfg;

typedef struct Node {
    struct Node *next_00; /* 0x00 */
    char pad_04[0xB];
    unsigned char far_0F; /* 0x0F */
    int arg_10;         /* 0x10 */
    struct Node *prev_14; /* 0x14 */
} Node;

typedef struct {
    char pad_00[0x40];
    Cfg *cfg_40;        /* 0x40 */
    unsigned char idx_44; /* 0x44 */
    char pad_45[0x13];
    Node *node_58;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags_64; /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, int c);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *e, Node *n, VEC3 *a, VEC3 *b, unsigned int fl);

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

static __inline__ void spawn(Node *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    unlinkNode(n);
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void Lvl07PipeLid_Moved__FP4Moby(Moby *self)
{
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    int bit;

    n = self->node_58;
    rec = &self->cfg_40->recs_04[self->idx_44];
    fl = (self->flags_64 & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl |= 0x80;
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
    bit = (self->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->arg_10)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    } else {
        unlinkNode(n);
    }
}
