/* Lvl04PistonBoss_Moved__FP4Moby -- 416 bytes. LEVEL11.REL 0x100F50 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * code-generation steering: redundant alias: `alt = base|1; fl = base|0x81;
 * if (record_0C==0) fl = alt;`.
 * Without it: Replacing alt with base|1 directly mismatches. The first
 * difference is near the end of the body, in the register allocation of the
 * flag value.
 *
 * Re-inserts the moby collision proxy into the dynamic world grid, choosing
 * the grid by the size of its collision box, then calls a virtual method of
 * the linked object.
 *
 * Adapted from OpenRAC/rac-sac-decomp
 * src/levels/10_carnival/ExpatGuard_Moved__FP4Moby.c.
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
    char pad_18[0xD8];
    unsigned int extra_flags; /* 0xF0 */
} Node;

typedef struct {
    char pad_00[0x28];
    void (*fn_28)(void *);
} VTable;

typedef struct {
    char pad_00[0x10];
    VTable *vtbl;       /* 0x10 */
} ClassInfo;

typedef struct {
    char pad_00[0x40];
    ClassInfo *cls;     /* 0x40 */
} Linked;

typedef struct {
    char pad_00[0x20];
    Linked *linked;     /* 0x20 */
} Target;

typedef struct {
    char pad_00[0x40];
    Cfg *model;         /* 0x40 */
    unsigned char model_index; /* 0x44 */
    char pad_45[0xF];
    Target *target_54;  /* 0x54 */
    Node *proxy;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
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

void Lvl04PistonBoss_Moved__FP4Moby(Moby *self)
{
    Node *n;
    Target *target;
    Linked *linked;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    rec = &self->model->records[self->model_index];
    n = self->proxy;
    target = self->target_54;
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
    fl2 = fl | n->extra_flags;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
    linked = target->linked;
    linked->cls->vtbl->fn_28(linked);
}
