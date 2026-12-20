/* Arena4Sudzer_Init__FP4Moby -- 488 bytes. LEVEL21.REL 0x0C2230 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: changed/disguised access (raw pointer cast); redundant
 * alias locals:: '*(void **)((char *)self + 0x54)' passed to
 * MOBY_InitTriggerLink although the struct has a field slot; locals
 * f/alt/fl2 are aliases (alt = f|1 then fl = f|0x81; if (a==0) fl = alt).
 *
 * Copies the object's matrix into its node, sets the node up, builds the
 * node's option word from the model record and the object flags, registers
 * the node with the near or far dynamic grid when a collision box is found,
 * then initialises the trigger link and the camera fader.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_194B58.c.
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
    float f[16];
} Mat;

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

typedef struct Node {
    unsigned short h_00;      /* 0x00 */
    unsigned char kind_02;    /* 0x02 */
    unsigned char far_03;     /* 0x03 */
    Moby *owner_04;           /* 0x04 */
    Mat mat_08;               /* 0x08 */
    int w_48;                 /* 0x48 */
    int w_4C;                 /* 0x4C */
    int w_50;                 /* 0x50 */
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    Mat mat_00;               /* 0x00 */
    Cfg *cfg_40;              /* 0x40 */
    unsigned char idx_44;     /* 0x44 */
    char pad_45[0x13];
    Node *node_58;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags_64;    /* 0x64 */
};

extern WorldGrid G_dynaGrid[];
extern int MOBY_InitTriggerLink__FP11TriggerLink(void *link);
extern void CameraFader_Init__FP4Moby(Moby *self);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);

static __inline__ void copyMat(Mat *d, const Mat *s)
{
    d->f[8] = s->f[8];
    d->f[9] = s->f[9];
    d->f[10] = s->f[10];
    d->f[11] = s->f[11];
    d->f[0] = s->f[0];
    d->f[1] = s->f[1];
    d->f[2] = s->f[2];
    d->f[3] = s->f[3];
    d->f[4] = s->f[4];
    d->f[5] = s->f[5];
    d->f[6] = s->f[6];
    d->f[7] = s->f[7];
    d->f[12] = s->f[12];
    d->f[13] = s->f[13];
    d->f[14] = s->f[14];
    d->f[15] = s->f[15];
}

static __inline__ void insertProxy(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->far_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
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

int Arena4Sudzer_Init__FP4Moby(Moby *self)
{
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int alt;
    unsigned int fl2;
    unsigned int f;

    n = self->node_58;
    copyMat(&n->mat_08, &self->mat_00);
    n->w_48 = 0;
    n->kind_02 = 2;
    n->h_00 = 0xFFFF;
    n->owner_04 = self;
    rec = &self->cfg_40->recs_04[self->idx_44];
    f = self->flags_64 & 0x1420;
    alt = f | 1;
    fl = f | 0x81;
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
    fl2 = fl | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self)) {
        insertProxy(n, &p0, &p1, fl2, isFar(&p0, &p1));
    }
    n->w_50 = 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(*(void **)((char *)self + 0x54))) {
        return 0;
    }
    n->w_4C = 0x2D;
    CameraFader_Init__FP4Moby(self);
    return 1;
}
