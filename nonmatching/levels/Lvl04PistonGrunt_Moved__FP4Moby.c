/* Lvl04PistonGrunt_Moved__FP4Moby -- 380 bytes. LEVEL11.REL 0x101808 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * code-generation steering: redundant alias: `alt = base|1; fl = base|0x81;
 * if (record_0C==0) fl = alt;`.
 * Without it: Four forms tried, each 24 words: alt replaced by base|1
 * inline, if/else, ternary, and base|1 first with an if for 0x81.
 *
 * Refreshes the collision proxy of a moved piston grunt: when its collision
 * box is found, the proxy is re-inserted into the dynamic world grid of the
 * pool chosen by its extent; otherwise it is unlinked from the grid.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_05_16BF40.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int record_0C;
    int record_10;
    int record_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *records;               /* 0x04 */
    char pad_08[0x43];
    unsigned char mode_4B;      /* 0x4B */
} Cfg;

typedef struct Node {
    struct Node *next;          /* 0x00 */
    char pad_04[0xB];
    unsigned char pool_index;   /* 0x0F */
    void *owner;                /* 0x10 */
    struct Node **prev_link;    /* 0x14 */
    unsigned int flags_18;      /* 0x18 */
} Node;

typedef struct {
    char pad_00[0x40];
    Cfg *model;                 /* 0x40 */
    unsigned char model_index;  /* 0x44 */
    char pad_45[0x13];
    Node *proxy;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Obj;

extern char G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec3 *a, Vec3 *b, void *owner);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(void *grid, void *link,
                                                                          Vec3 *a, Vec3 *b, unsigned int flags);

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

static __inline__ void insertProxy(Node *n, Vec3 *a, Vec3 *b, unsigned int fl, int idx)
{
    unlinkProxy(n);
    n->pool_index = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(G_dynaGrid + idx * 0x68, n, a, b, fl);
}

static __inline__ int selectPool(Vec3 *a, Vec3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void Lvl04PistonGrunt_Moved__FP4Moby(Obj *o)
{
    Node *n;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    rec = &o->model->records[o->model_index];
    n = o->proxy;
    base = o->flags & 0x1420;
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
    if (o->model->mode_4B == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | n->flags_18;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
}
