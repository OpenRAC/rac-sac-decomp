/* ZillaBotRadar_Init__FP4Moby -- 316 bytes. LEVEL5.REL 0x0DB320 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x22; 4 of 79 words differ.
 * The function matches apart from the registers holding the two small
 * constants stored into the record: the attempt gives the kind constant and
 * the id constant each other's registers, so the two byte and halfword
 * stores swap registers. Register allocation class.
 *
 * Initializes a radar object. It sets up the tie link, fills the radar
 * record (kind, cleared id, owner), builds a flag word from the
 * configuration entry, probes the collision box, and when found records a
 * size class and adds the record to the dynamic grid. It always returns 1.
 *
 * Reopen by swapping the source order of the kind and id stores, so the
 * allocator assigns the two small constants in the opposite sequence.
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
} Entry;

typedef struct {
    char pad_00[4];
    Entry *entries_04;
    char pad_08[0x43];
    unsigned char sel_4B;
} Cfg;

typedef struct Moby Moby;

typedef struct {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char size_03;
    Moby *owner_04;
    int w_08;
} Rec;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    void *tie_54;
    Rec *rec_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern WorldGrid G_dynaGrid[];
extern void MOBY_InitTieLink__FP7TieLink(void *link);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Rec *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

static __inline__ int isFar(VEC3 *a, VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void spawn(Rec *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->size_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int ZillaBotRadar_Init__FP4Moby(Moby *self)
{
    Rec *r;
    Entry *e;
    unsigned int base;
    unsigned int alt;
    unsigned int flags;
    unsigned int draw;
    VEC3 p0;
    VEC3 p1;

    r = self->rec_58;
    MOBY_InitTieLink__FP7TieLink(self->tie_54);
    r->kind_02 = 2;
    r->id_00 = 0xFFFF;
    r->owner_04 = self;
    base = self->flags_64 & 0x1420;
    e = &self->cfg_40->entries_04[self->idx_44];
    alt = base | 1;
    flags = base | 0x81;
    if (e->a_0C == 0) {
        flags = alt;
    }
    if (e->b_10 != 0) {
        flags |= 0x100;
    }
    if (e->c_14 != 0) {
        flags |= 0x200;
    }
    if (self->cfg_40->sel_4B == 1) {
        flags |= 0x800;
    }
    if ((self->flags_64 >> 3) & 1) {
        flags |= 0x400;
    }
    draw = flags | 0x1000;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(r, &p0, &p1, draw, isFar(&p0, &p1));
    }
    r->w_08 = 0;
    return 1;
}
