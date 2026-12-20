/* Level08Crate_Init__FP4Moby -- 444 bytes. LEVEL22.REL 0x0EE2B8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x90; 4 of 111 words differ.
 * Almost everything matches. In the call that destroys the linked moby, the
 * reload of the linked moby into the first argument register is placed in
 * the call's delay slot, while retail does that load before the other
 * argument setups and fills the delay slot with a constant. Mismatch class
 * is instruction scheduling.
 *
 * Sets up a crate's node (copying its height, flagging the object when
 * requested), replaces the linked moby with a spawner template or -1 if its
 * titanium bolt was already found, destroys the linked moby, builds an
 * option word from the record and object flags, and adds the node to the
 * near or far dynamic grid.
 *
 * Reopen with the linked moby read once into a local before the template
 * step and used for both the template call and the destroy call, which may
 * change where the compiler places the reload.
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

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

typedef struct Obj Obj;

typedef struct {
    char pad_00[0x1C];
    unsigned char id_1C;
} Bolt;

typedef struct Link {
    char pad_00[0x54];
    Bolt *bolt_54;
} Link;

typedef struct {
    char pad_00[0xC];
    Link *link_0C;
    unsigned char b_10;
} Hdr;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int w_14;
    int w_18;
    float f_1C;
    unsigned int w_20;
} Node;

struct Obj {
    char pad_00[0x34];
    float f_34;
    char pad_38[8];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Hdr *hdr_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern unsigned int G_levelId;
extern Grid G_dynaGrid[];
extern int GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(unsigned int level, unsigned int id);
extern unsigned int Spawner_CreateTemplate__FP4Moby(Link *l);
extern void MOBY_DestroyMoby__FP4MobybN21(Link *l, int a, int b, int c);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const Obj *o);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(Grid *g, Node *n, const Vec4 *a, const Vec4 *b, unsigned int fl);

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

int Level08Crate_Init__FP4Moby(Obj *o)
{
    Node *n;
    Hdr *h;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int f;

    n = o->node_58;
    h = o->hdr_54;
    o->b_76 = 0x32;
    o->b_77 = 0x32;
    n->w_18 = 0;
    n->f_1C = o->f_34;
    if (h->b_10 != 0) {
        o->flags_64 |= 0x800000;
    }
    if (h->link_0C != 0) {
        unsigned int tmpl;

        if (GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(G_levelId, h->link_0C->bolt_54->id_1C) != 0) {
            tmpl = 0xFFFFFFFF;
        } else {
            tmpl = Spawner_CreateTemplate__FP4Moby(h->link_0C);
        }
        n->w_20 = tmpl;
        MOBY_DestroyMoby__FP4MobybN21(h->link_0C, 0, 0, 1);
    }
    n->owner_10 = o;
    n->kind_0E = 2;
    n->w_14 = 0;
    n->w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    f = o->flags_64 & 0x1420;
    fl = f | 1;
    if (rec->a_0C != 0) {
        fl = f | 0x81;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (o->cfg_40->sel_4B == 1) {
        fl |= 0x800;
    }
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, o)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    }
    return 1;
}
