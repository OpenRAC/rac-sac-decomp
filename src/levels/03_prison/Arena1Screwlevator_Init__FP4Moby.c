/* Arena1Screwlevator_Init__FP4Moby -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the Arena 1 screwlevator: sets up its proxy node, builds the
 * collision flags from the model record, registers the proxy in the dynamic
 * world grid, spawns six screw chunks and stores the invalid sound handle
 * when the trigger link is present.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_165900.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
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

typedef struct Obj Obj;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char pool_0F;
    Obj *owner_10;
    int link_14;
    void *chunks_18[6];
    char pad_30[0];
} Node;

struct Obj {
    char pad_00[0x40];
    Cfg *model;
    unsigned char model_index;
    char pad_45[0xF];
    int *trigger_54;
    Node *proxy;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern int G_invalidSoundHandle;
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec3 *a, Vec3 *b, const Obj *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(Entry *e, Node *n, const Vec3 *a, const Vec3 *b, unsigned int fl);
extern void *ScrewChunk_Spawn__FUiP4MobyP7MATRIX4(unsigned int i, Obj *o, Obj *m);

static __inline__ int selectPool(Vec3 *a, Vec3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(Node *n, Vec3 *a, Vec3 *b, unsigned int fl, int idx)
{
    n->pool_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int Arena1Screwlevator_Init__FP4Moby(Obj *self)
{
    Node *n;
    int *trig;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;
    unsigned int i;

    n = self->proxy;
    trig = self->trigger_54;
    self->flags |= 0x400;
    n->kind_0E = 2;
    n->owner_10 = self;
    n->link_14 = 0;
    n->w_00 = 0;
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_10) != 0) {
        spawn(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    }
    for (i = 0; i < 6; i++) {
        n->chunks_18[i] = ScrewChunk_Spawn__FUiP4MobyP7MATRIX4(i, self, self);
    }
    if (trig[1] == 0) {
        return 0;
    }
    *(int *)((char *)n + 0x30) = G_invalidSoundHandle;
    return 1;
}
