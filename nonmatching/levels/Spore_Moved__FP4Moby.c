/* Spore_Moved__FP4Moby -- 536 bytes. LEVEL22.REL 0x10E7E8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x178; 17 of 134 words differ.
 * Everything up to the proxy-insertion tail matches. In the tail, retail
 * sets up the bounds-pointer argument before the null test on the old link
 * and keeps the grid-pool index copy in a3, while the compiled code does
 * the argument setup after the test and keeps the index copy in a2. The
 * rest of the unlink and insert sequence is the same instructions shifted
 * by one slot. The grid-base address in that tail also differs in its
 * relocation: the compiled object relocates it against the grid table,
 * while the retail has no relocation there. Mismatch class: register
 * allocation combined with scheduling of the inlined helper, plus a
 * relocation difference on the grid address.
 *
 * Casts a ray down to the world and nudges the moby upward toward a fixed
 * height above the ground, then rebuilds the collision flags from its model
 * record and re-inserts its collision proxy into the dynamic world grid
 * (choosing the grid by the size of its collision box), or just unlinks it
 * if no box is available.
 *
 * Reopen with the inlined insert and unlink helpers hand-expanded into the
 * function body (or the pool index computed into its own variable before
 * the unlink), since retail evaluates the p0 address argument before the
 * unlink branch and the current inline-helper shape orders it after.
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
    char pad_00[0xC];
    float f_0C;
    char pad_10[0x58];
} WorldGrid;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern WorldGrid G_dynaGrid[];
extern void MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(float *t, CollSurfaceInfo *info, VEC3 *pos, float h, int a, int b, Moby *self);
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

void Spore_Moved__FP4Moby(Moby *self)
{
    Proxy *proxy;
    VEC3 *pos;
    Node *n;
    Rec *rec;
    float t;
    float d;
    CollSurfaceInfo info;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    pos = (VEC3 *)&self->pos;
    proxy = self->proxy;
    MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(&t, &info, pos, pos->y - G_dynaGrid[0].f_0C, 8, 0, self);
    if (t < 0.8f) {
        d = 0.8f - t;
        if (d < 0.06666667f) {
            self->pos.y += d;
        } else {
            self->pos.y += 0.06666667f;
        }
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
    fl2 = fl | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
}
