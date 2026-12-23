/* Sharkaangler_Init__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the shark angler to the near or far dynamic grid, then, when both of
 * its triggers are set, resets its flashlight, its bobbing and its animation.
 *
 * Adapted from rac-sac-decomp src/levels/31_treehouse/MayBeKitten_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;
} MobyType;

typedef struct Moby Moby;

typedef struct {
    void *next;                 /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;         /* 0x0E */
    unsigned char grid;         /* 0x0F */
    Moby *owner;                /* 0x10 */
    void *previous;             /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    float m[4][3];
} MATRIX43;

typedef struct {
    WorldGridTransientLink link;
    void *light;                /* 0x18 */
    unsigned char lit;          /* 0x1C */
    char pad_1D[3];
    MATRIX43 lightMatrix;       /* 0x20 */
    int attacks;                /* 0x50 */
    float bobSpeed;             /* 0x54 */
    float restHeight;           /* 0x58 */
    float bobOffset;            /* 0x5C */
} SharkaanglerState;

typedef struct {
    void *attackTrigger;        /* 0x00 */
    void *activeTrigger;        /* 0x04 */
} SharkaanglerParams;

typedef struct {
    char pad_00[0xB0];
    void (*postAnim)(Moby *);   /* 0xB0 */
} MobyAnimState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[4];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[2];
    MobyAnimState *anim;        /* 0x48 */
    char pad_4C[8];
    SharkaanglerParams *params; /* 0x54 */
    SharkaanglerState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[4];
    unsigned int color;         /* 0x6C */
    char pad_70[7];
    unsigned char updateDistance; /* 0x77 */
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const void *src);
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);
extern void Sharkaangler_PostAnim__FP4Moby(Moby *self);

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

int Sharkaangler_Init__FP4Moby(Moby *self)
{
    SharkaanglerState *state = self->state;
    SharkaanglerParams *params = self->params;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;
    unsigned int gridAttributes;
    unsigned int base;
    unsigned int alt;

    state->link.kind = 2;
    state->link.owner = self;
    state->link.previous = 0;
    state->link.next = 0;
    form = &self->type->forms[self->form];
    base = self->flags & 0x1420;
    alt = base | 1;
    attributes = base | 0x81;
    if (form->unk_0C == 0) {
        attributes = alt;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    gridAttributes = attributes | 0x1410;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self) != 0) {
        AddToGrid(&state->link, &min, &max, gridAttributes, IsLarge(&min, &max));
    }
    if (params->attackTrigger != 0 && params->activeTrigger != 0) {
        state->light = 0;
        state->lit = 0;
        self->color = 0xFFCAF8D3;
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&state->lightMatrix, self);
        state->attacks = 0;
        state->bobSpeed = 0.0f;
        state->restHeight = self->pos.y - 0.7f;
        state->bobOffset = 0.7f;
        self->anim->postAnim = Sharkaangler_PostAnim__FP4Moby;
        MOBY_SnapMobyAnimRandStart__FP4MobyUi(self, 0);
        self->mode = 0;
        self->updateDistance = 0x3C;
        return 1;
    }
    return 0;
}
