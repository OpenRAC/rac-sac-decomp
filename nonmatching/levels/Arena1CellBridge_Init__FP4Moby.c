/* Arena1CellBridge_Init__FP4Moby -- 368 bytes. LEVEL3.REL 0x0BAE78 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x126; 9 of 92 words differ.
 * Everything up to the tail matches. In the tail, the compiler loads the
 * high half of the invalid sound handle address into a0 where retail uses
 * v1, and issues the handle load before the epilogue restores, where retail
 * issues it after several of them. The low-half relocation also differs:
 * the compiled load's relocation names the global, while retail's is
 * against a local symbol and reaches a different address. The tail mismatch
 * therefore combines a relocation difference with register and scheduling
 * differences.
 *
 * Initializes a cell bridge object's grid link node, builds a grid flag
 * word from its collision record and flags, gets its collision box and, if
 * available, adds it to the near or far dynamic grid, then stores an offset
 * and the invalid sound handle into the node and clears a flag bit.
 *
 * Reopen by changing how the sound handle is referenced, such as a
 * file-local declaration or a differently typed object, since retail's
 * low-half relocation is against a local symbol while the compiled code
 * uses the global. Moving the handle store relative to the offset store may
 * then change the register and load placement.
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

struct Moby;

typedef struct Node {
    int next_00;
    char pad_04[0xA];
    unsigned char b_0E;
    unsigned char far_0F;
    struct Moby *moby_10;
    int prev_14;
    float f_18;
    char pad_1C[0xC];
    int w_28;
} Node;

typedef struct Moby {
    char pad_00[0x34];
    float f_34;
    char pad_38[8];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    struct Moby **pp_54;
    Node *node_58;
    char pad_5C[8];
    int flags_64;
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int G_invalidSoundHandle;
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

int Arena1CellBridge_Init__FP4Moby(Moby *self)
{
    Node *n;
    Moby **pp;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int keep;

    n = self->node_58;
    pp = self->pp_54;
    n->b_0E = 2;
    n->moby_10 = self;
    n->prev_14 = 0;
    n->next_00 = 0;
    keep = self->flags_64 & 0x1420;
    rec = &self->cfg_40->recs_04[self->idx_44];
    fl = keep | 1;
    if (rec->a_0C != 0) {
        fl = keep | 0x81;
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
    if (((unsigned int)self->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    n->f_18 = self->f_34 - (*pp)->f_34;
    n->w_28 = G_invalidSoundHandle;
    self->flags_64 &= ~0x10;
    return 1;
}
