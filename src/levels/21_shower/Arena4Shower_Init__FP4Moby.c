/* Arena4Shower_Init__FP4Moby -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the object's slot, initialises its grid link, builds its flag word,
 * registers its bounds in the near or far dynamic grid, then sets up the
 * shower's particle material and stores the registered particle system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_18A890.c.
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

typedef struct {
    int w_00;
    int w_04;
} Slot;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Moby *owner_10;
    int link_14;
    char pad_18[0x30];
    int w_48;
    int w_4C;
    int w_50;
    unsigned char b_54;
    char pad_55[3];
    int w_58;
} Link;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Slot *slot_54;
    Link *link_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    int w_70;
};

extern WorldGrid G_dynaGrid[];
extern int D_L21_003478AC;
extern int D_L21_0028D280;

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *g, Link *l, const VEC3 *a, const VEC3 *b, unsigned int fl);
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int tex, int zwrite, int colorkey, int alphakey, int texwrap, int bloom, int blend, int vfmt, int prim);
extern int DUST_RegisterParticleSystem__FUi(int handle);

static __inline__ void spawn(Link *n, VEC3 *a, VEC3 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}


int Arena4Shower_Init__FP4Moby(Moby *self)
{
    Link *n;
    Slot *slot;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int base;
    int far;
    float dx;
    float dz;

    slot = self->slot_54;
    n = self->link_58;
    if (slot->w_04 == 0 || slot->w_00 == 0) {
        return 0;
    }
    self->w_70 = 0;
    n->kind_0E = 2;
    n->w_48 = 0;
    n->w_4C = 0;
    n->w_50 = 0;
    n->b_54 = 0;
    n->w_58 = 0;
    n->owner_10 = self;
    n->link_14 = 0;
    n->w_00 = 0;
    rec = &self->cfg_40->recs_04[self->idx_44];
    base = self->flags_64 & 0x1420;
    fl = base | 1;
    if (rec->a_0C != 0) {
        fl = base | 0x81;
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
    if ((self->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        dx = p1.x - p0.x;
        dz = p1.z - p0.z;
        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        spawn(n, &p0, &p1, fl, far);
    }
    D_L21_0028D280 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L21_003478AC, 0, 0, 1, 1, 0, 1, 10, 0));
    return 1;
}
