/* GenericTieForm_Moved__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when a generic tie form moved: recomputes the collision flags of
 * the tie record, then re-registers its proxy link in the dynamic world grid
 * (if the moby still has collision bounds) or unlinks it.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_05_16BF40.c.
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
} Rec;                          /* size 0x34 */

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
} Node;

typedef struct Moby {
    char pad_00[0x40];
    Cfg *model;                 /* 0x40 */
    unsigned char model_index;  /* 0x44 */
    unsigned char flag_45;      /* 0x45 */
    char pad_46[0x12];
    Node *proxy;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec3 *a, Vec3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, Node *link, const Vec3 *a, const Vec3 *b, unsigned int fl);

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
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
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

void GenericTieForm_Moved__FP4Moby(Moby *o)
{
    Node *n;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;
    unsigned int extra;

    extra = 0x1000;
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
    if (o->flag_45 != 1) {
        extra = 0;
    }
    fl2 = fl | extra;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
}
