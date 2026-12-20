/* DoorHinge_Init__FP4Moby -- 336 bytes. LEVEL16.REL 0x0DE7B8 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x122; 10 of 84 words differ.
 * Only the tail differs. The compiled code loads the global invalid-sound
 * handle early, before the flag store and the epilogue register restores,
 * while retail loads it after the flag store and the restores, using a
 * different register for the address high half. The stores and restores are
 * reordered accordingly. The load's relocation also differs: the compiled
 * code names the global on the low-half relocation, while retail's low-half
 * reference is a local one paired with the high half. Mismatch class:
 * instruction scheduling, plus a symbol-reference difference at the handle
 * load.
 *
 * Initializes the door hinge's attached node: sets its kind and a 15.0
 * threshold, builds a grid flag word from the config record, probes the
 * collision box and adds the node to the near or far dynamic grid, then
 * sets a moby flag, stores the invalid sound handle in the node and returns
 * 1.
 *
 * Reopen with the handle's global declared with a different type (a handle
 * struct or const) or read through a local, since that changes how far the
 * load can be hoisted past the flag store.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC3;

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
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
    float f_18;
    unsigned char b_1C;
    char pad_1D[3];
    int w_20;
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern int G_invalidSoundHandle;
extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(Node *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int DoorHinge_Init__FP4Moby(Moby *self)
{
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    n = self->node_58;
    n->kind_0E = 2;
    n->f_18 = 15.0f;
    n->b_1C = 0;
    n->owner_10 = self;
    n->link_14 = 0;
    n->w_00 = 0;
    rec = &self->cfg_40->recs_04[self->idx_44];
    base = self->flags_64 & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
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
    fl2 = fl | 0x410;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(n, &p0, &p1, fl2, isFar(&p0, &p1));
    }
    self->flags_64 |= 0x10;
    n->w_20 = G_invalidSoundHandle;
    return 1;
}
