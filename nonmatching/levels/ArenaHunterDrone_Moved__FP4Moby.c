/* ArenaHunterDrone_Moved__FP4Moby -- 372 bytes. LEVEL3.REL 0x0C4FA8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x5; 16 of 93 words differ.
 * The body has the same shape as retail, but the compiler keeps the object
 * pointer in a different early register than retail, which shifts
 * temporaries throughout the flag computation and the loads from the
 * record. The mismatch class is register allocation, and it ripples through
 * the rest of the flag building.
 *
 * Rebuilds the grid flag word for a drone's link node from its collision
 * record and object flags, probes the collision box, and re-adds the node
 * into the near or far dynamic grid after unlinking it, or just unlinks it
 * when no box is available.
 *
 * Reopen with a form that changes how the object pointer is first copied or
 * used, for example computing the flag word from the object flags before
 * loading the config pointer, or removing the extra config and flag locals
 * so the pointer is not copied into a temporary.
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

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    struct Moby *moby_10;
    struct Node *prev_14;
} Node;

typedef struct Drone {
    char pad_000[0x368];
    Node link_368;
} Drone;

typedef struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Drone *drone_58;
    char pad_5C[8];
    unsigned int flags_64;
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

static __inline__ void spawn(Node *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    unlinkNode(n);
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void ArenaHunterDrone_Moved__FP4Moby(Moby *self)
{
    Drone *d;
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;

    Cfg *cfg;
    unsigned int flags;

    cfg = self->cfg_40;
    d = self->drone_58;
    n = &d->link_368;
    flags = self->flags_64;
    rec = &cfg->recs_04[self->idx_44];
    fl = (flags & 0x1420) | 0x81;
    if (rec->a_0C == 0) {
        fl = (flags & 0x1420) | 1;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (cfg->sel_4B == 1) {
        fl |= 0x800;
    }
    fl2 = fl | 0x410;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->moby_10)) {
        spawn(n, &p0, &p1, fl2, isFar(&p0, &p1));
    } else {
        unlinkNode(&d->link_368);
    }
}
