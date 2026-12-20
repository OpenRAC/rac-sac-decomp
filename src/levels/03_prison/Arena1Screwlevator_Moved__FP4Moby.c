/* Arena1Screwlevator_Moved__FP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moved-callback for the Arena 1 screwlevator: rebuilds the collision flags
 * from the model's record, then re-registers the moby's proxy in the dynamic
 * world grid (or unlinks it when no collision box is found).
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_05_16BF40.c.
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
    Rec *records;
    char pad_08[0x43];
    unsigned char mode_4B;
} Cfg;

typedef struct Node {
    struct Node *next;
    char pad_04[0xB];
    unsigned char pool_index;
    void *owner;
    struct Node **prev_link;
} Node;

typedef struct {
    char pad_00[0x40];
    Cfg *model;
    unsigned char model_index;
    char pad_45[0x13];
    Node *proxy;
    char pad_5C[8];
    unsigned int flags;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec3 *a, Vec3 *b, void *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(Entry *e, Node *n, Vec3 *a, Vec3 *b, unsigned int fl);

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

void Arena1Screwlevator_Moved__FP4Moby(Obj *o)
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
    fl2 = fl | 0x410;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
}
