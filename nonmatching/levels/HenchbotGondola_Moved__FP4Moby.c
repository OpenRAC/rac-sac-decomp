/* HenchbotGondola_Moved__FP4Moby -- 388 bytes. LEVEL11.REL 0x0E22D8 (1 placement).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * code-generation steering; types contradicting evidence; untouched fields:
 * `bit` copy; `alt`/`fl2`-style aliases (`attr = fl|0x10`); the else branch
 * re-inlines the unlink by hand with a different alias
 * (`state->node_08.next_00`) although unlinkNode() exists; `int arg_10`
 * passed as `const void *`; unused `char pad_18[0xAB]; live_C3`.
 *
 * Called when the henchbot gondola has moved: re-tests its collision box
 * and either re-adds the node to the world grid (flagged near or far) or
 * unlinks it.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_16A910.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[4];
    struct Rec *recs_04;
    char pad_08[0x43];
    unsigned char sel_4B;
} Cfg;

typedef struct Rec {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct Node Node;
struct Node {
    Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    int arg_10;
    Node **prev_14;
    char pad_18[0xAB];
    unsigned char live_C3;
};

typedef struct {
    char pad_00[8];
    Node node_08;
} State;

typedef struct {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *a, Vec4 *b, const void *c);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(void *grid, void *link, const Vec4 *a, const Vec4 *b, int flags);

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev_14 != 0) {
        *n->prev_14 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    unlinkNode(n);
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

void HenchbotGondola_Moved__FP4Moby(Obj *self)
{
    Vec4 p0;
    Vec4 p1;
    Cfg *cfg;
    Rec *rec;
    State *state;
    Node *n;
    unsigned int flags;
    unsigned int fl;
    unsigned int attr;
    unsigned int base;
    unsigned int alt;
    int bit;

    cfg = self->cfg_40;
    rec = &cfg->recs_04[self->idx_44];
    state = self->state_58;
    flags = self->flags_64;
    base = flags & 0x1420;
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
    if (cfg->sel_4B == 1) {
        fl |= 0x800;
    }
    bit = (flags >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    n = &state->node_08;
    attr = fl | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->arg_10)) {
        spawn(n, &p0, &p1, attr, isFar(&p0, &p1));
    } else {
        if (n->prev_14 != 0) {
            *n->prev_14 = state->node_08.next_00;
            if (state->node_08.next_00 != 0)
                state->node_08.next_00->prev_14 = n->prev_14;
            n->prev_14 = 0;
        }
    }
}
