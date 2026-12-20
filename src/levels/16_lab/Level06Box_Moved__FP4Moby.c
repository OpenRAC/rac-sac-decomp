/* Level06Box_Moved__FP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a flag word, probes the collision box, then unlinks the node and
 * spawns it into the dynamic grid with a near or far entry, or just unlinks
 * it when the probe fails. Afterwards it moves the attached transform to the
 * object position, raises it by a per-node table offset and recomputes the
 * inverse matrix.
 *
 * Adapted from rac-sac-decomp nonmatching/levels/OperaShared_Moved__FP4Moby.c.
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
    char pad_18[0x1B0];
    unsigned char step_1C8;
} Node;

typedef struct {
    char pad_00[4];
    float mat_04[16];   /* 0x04 */
    float inv_44[16];   /* 0x44 */
} Xform;

typedef struct {
    char pad_00[8];
    Xform *xf_08;
} Attach;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Attach *att_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern float D_L16_002B95E0[];
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintOrthogonalEnum(float *out, const float *in, int hint);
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

void Level06Box_Moved__FP4Moby(Obj *o)
{
    Node *n;
    Attach *att;
    Xform *xf;
    float *d;
    float *p;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int base;

    n = o->node_58;
    rec = &o->cfg_40->recs_04[o->idx_44];
    base = o->flags_64 & 0x1420;
    fl = base | 1;
    if (rec->a_0C != 0) {
        fl = base | 0x81;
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
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    att = o->att_54;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->arg_10)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    } else {
        unlinkNode(n);
    }
    xf = att->xf_08;
    if (xf != 0) {
        d = &xf->mat_04[12];
        p = &o->pos_30.x;
        d[0] = p[0];
        d[1] = p[1];
        d[2] = p[2];
        att->xf_08->mat_04[13] += D_L16_002B95E0[n->step_1C8];
        VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintOrthogonalEnum(att->xf_08->inv_44, att->xf_08->mat_04, 0);
    }
}
