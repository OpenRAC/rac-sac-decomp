/* SecurityLaserStatic_Init__FP4Moby -- 412 bytes. LEVEL1.REL 0x0FCFF8 (6 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant copies / disguised selection (steering): locals
 * base, alt, fl2: alt = base | 1; fl = base | 0x81; if (rec->a_0C == 0) fl
 * = alt;... fl2 = fl | 0x10;. Without it: SL1 (fully natural: fl =
 * flags&0x1420; if a!=0 fl|=0x81 else fl|=1; fl|=0x10): LEVEL1.REL first
 * difference at body byte 0x4 (prologue register assignment, s0/s1
 * swapped), 0/6 exact.
 *
 * Initialises a static security laser: sets its state and flags from
 * whether its door is open, prepares the attached node, builds the
 * collision flag word, probes two points and adds the node to the near or
 * far grid.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/Doppleganger_Spawn__FP4Moby.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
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
    unsigned char on_00;
    unsigned char b_01;
} Params;

typedef struct Node {
    unsigned short h_00;
    unsigned char kind_02;
    unsigned char far_03;
    Moby *owner_04;
} Node;

typedef struct {
    char pad_00[4];
    Node sub_04;
    char pad_0C[0x114];
    int snd_120;
} NodeHead;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char b_45;
    unsigned char b_46;
    char pad_47[0xD];
    Params *par_54;
    NodeHead *node_58;
    unsigned int door_5C;
    char pad_60[4];
    unsigned int flags_64;
    char pad_68[0xC];
    unsigned short h_74;
};

extern WorldGrid G_dynaGrid[];
extern int G_invalidSoundHandle;
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int id);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *a, VEC3 *b, const Moby *m);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *g, Node *n, const VEC3 *a, const VEC3 *b, unsigned int fl);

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
    n->far_03 = idx;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

int SecurityLaserStatic_Init__FP4Moby(Moby *self)
{
    NodeHead *head;
    Params *par;
    Node *n;
    Rec *rec;
    VEC3 p0;
    VEC3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    self->b_45 = 0;
    head = self->node_58;
    par = self->par_54;
    if (GLOBALVARS_IsDoorOpen__FUi(self->door_5C) != 0) {
        self->b_46 = 2;
        self->h_74 = 0xFFFB;
        par->b_01 = 0;
    } else {
        self->b_46 = 0;
        self->h_74 = 0xFFFE;
    }
    if (par->on_00 == 0) {
        self->h_74 |= 2;
    } else {
        self->h_74 &= ~2;
    }
    n = &head->sub_04;
    head->snd_120 = G_invalidSoundHandle;
    n->owner_04 = self;
    n->kind_02 = 2;
    n->h_00 = 0xFFFF;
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
    if ((self->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner_04) != 0) {
        spawn(n, &p0, &p1, fl2, isFar(&p0, &p1));
    }
    return 1;
}
