/* BeeDog_Init__FP4Moby -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises a BeeDog: sets up its proxy node, builds the collision flags
 * from the model record, registers the proxy in the dynamic world grid,
 * installs the joint callback, and starts the idle blend animation when the
 * trigger link initialises.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1C5B90.c.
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
    float f_18;
    float f_1C;
} Node;

typedef struct {
    char pad_00[0xB4];
    void *callback_B4;
} Ext;

struct Obj {
    char pad_00[0x34];
    float z_34;
    char pad_38[8];
    Cfg *model;
    unsigned char model_index;
    char pad_45[3];
    Ext *ext_48;
    char pad_4C[8];
    void *trigger_54;
    Node *proxy;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern float D_L31_00248080;
extern void BeeDog_ModifyJoints__FP4Moby(Obj *self);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec3 *a, Vec3 *b, const Obj *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(Entry *e, Node *n, const Vec3 *a, const Vec3 *b, unsigned int fl);
extern int MOBY_InitTriggerLink__FP11TriggerLink(void *link);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Obj *self, unsigned int anim, float blend, int loop, int flag, float rate);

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

int BeeDog_Init__FP4Moby(Obj *self)
{
    Node *n;
    void *trig;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    n = self->proxy;
    trig = self->trigger_54;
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
    fl2 = fl | 0x1010;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    }
    self->ext_48->callback_B4 = BeeDog_ModifyJoints__FP4Moby;
    if (MOBY_InitTriggerLink__FP11TriggerLink(trig) == 0) {
        return 0;
    }
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 5, 0.125f, 0, 1, 0.0f);
    n->f_18 = 0.0f;
    n->f_1C = 0.0f;
    self->z_34 = self->z_34 + D_L31_00248080;
    return 1;
}
