/* Lvl07Pipe_Init__FP4Moby -- 344 bytes. LEVEL19.REL 0x0F9E58 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias/copy (alt = base | 1 then fl = alt):: alt
 * = base | 1; fl = base | 0x81; if (rec->a_0C == 0) fl = alt;. Without it:
 * flag word register allocation, movn vs movz (same class as
 * PileOfLucre_Init).
 *
 * Initialises the moby's attached node (kind 2, owner back-reference, sound
 * handle), builds the grid flag word, probes two points and, when found,
 * adds the node to the near or far dynamic grid. Always returns 1.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/Lvl07PileOfLucre_Init__FP4Moby.c.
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

typedef struct Node {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char far_03;
    Moby *owner_04;
    unsigned char flag_08;
    char pad_09[3];
    int snd_0C;
} Node;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char mode_45;
    char pad_46[0x12];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char t_76;
    unsigned char t_77;
};

extern int G_invalidSoundHandle;
extern WorldGrid G_dynaGrid[];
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

int Lvl07Pipe_Init__FP4Moby(Moby *self)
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
    n->flag_08 = (self->mode_45 != 2);
    n->snd_0C = G_invalidSoundHandle;
    self->t_77 = 0x3C;
    self->t_76 = 0x3C;
    n->owner_04 = self;
    n->kind_02 = 2;
    n->id_00 = 0xFFFF;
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, self) != 0) {
        spawn(n, &p0, &p1, fl2, isFar(&p0, &p1));
    }
    return 1;
}
