/* Lvl01Tank_Moved__FP4Moby -- 460 bytes. LEVEL1.REL 0x0EB660 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias or copy:: same alt/base/fl/fl2 chain as
 * Lvl07Camera_Moved ('alt = base | 1; fl = base | 0x81; if (rec->record_0C
 * == 0) fl = alt; fl2 = fl | 0x1010'). Without it: first difference at body
 * byte 0x52, 11 words differ (0/2 placements).
 *
 * Snaps the moby to a valid navigation position, then re-inserts its
 * collision proxy into the dynamic world grid, choosing the grid by the
 * size of its collision box.
 *
 * Adapted from OpenRAC/rac-sac-decomp
 * nonmatching/levels/Lvl07Camera_Moved__FP4Moby.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0xC];
    int record_0C;      /* 0x0C */
    int record_10;      /* 0x10 */
    int record_14;      /* 0x14 */
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *records;       /* 0x04 */
    char pad_08[0x43];
    unsigned char mode_4B; /* 0x4B */
} Cfg;

typedef struct Node {
    struct Node *next;  /* 0x00 */
    char pad_04[0xB];
    unsigned char pool_index; /* 0x0F */
    void *owner;        /* 0x10 */
    struct Node **prev_link; /* 0x14 */
} Node;

typedef struct {
    char pad_00[8];
    Node link;          /* 0x08 */
} Proxy;

typedef struct {
    char pad_00[0x30];
    VEC4 pos;           /* 0x30 */
    Cfg *model;         /* 0x40 */
    unsigned char model_index; /* 0x44 */
    char pad_45[0xF];
    void *nav_54;       /* 0x54 */
    Proxy *proxy;       /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int G_levelId;
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float f, float *out, int b);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(void *nav, VEC4 *pos);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, void *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, VEC3 *a, VEC3 *b, unsigned int fl);

static __inline__ void unlinkProxy(Node *n)
{
    if (n->prev_link != 0) {
        *n->prev_link = n->next;
        if (n->next != 0) {
            n->next->prev_link = n->prev_link;
        }
        n->prev_link = 0;
    }
}

static __inline__ void insertProxy(Node *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    unlinkProxy(n);
    n->pool_index = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ int selectPool(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void Lvl01Tank_Moved__FP4Moby(Moby *self)
{
    void *nav;
    Proxy *proxy;
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    nav = self->nav_54;
    proxy = self->proxy;
    if (G_levelId == 1) {
        GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.5f, 0, 1);
    }
    n = &proxy->link;
    rec = &self->model->records[self->model_index];
    base = self->flags & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->record_0C == 0) {
        fl = alt;
    }
    if (rec->record_10 != 0) {
        fl |= 0x100;
    }
    if (rec->record_14 != 0) {
        fl |= 0x200;
    }
    if (self->model->mode_4B == 1) {
        fl |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(nav, &self->pos);
}
