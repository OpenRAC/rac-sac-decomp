/* OmniKeyLock_Init__FP4Moby -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the lock's effect item, applies the unlocked state to the lock and
 * its linked object, sets the draw and update distances and the lock colour, and
 * adds the lock to the near or far dynamic grid.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

/* Collision template of one form of an object type. */
typedef struct {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;
} MobyType;

/* The lock's effect: an EffectCallback with its own virtual table. */
typedef struct {
    void *next;                     /* 0x00 */
    void *target;                   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} OmniKeyLockItem;

typedef struct {
    unsigned short handle;          /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    Moby *owner;                    /* 0x04 */
} GridLink;

typedef struct {
    GridLink link;                  /* 0x00 */
    Moby *moby;                     /* 0x08 */
    unsigned char unlocked;         /* 0x0C */
    char pad_0D[3];
    OmniKeyLockItem item;           /* 0x10 */
} LockState;

typedef struct {
    Moby *controller;               /* 0x00 */
    char pad_04[0x14];
    unsigned char updateDistance;   /* 0x18 */
    unsigned char drawDistance;     /* 0x19 */
} LockParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LockParams *params;             /* 0x54 */
    LockState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern unsigned char g_moby_firstInit;
extern const char _vt$14EffectCallback[];
extern const char _vt$15OmniKeyLockItem[];
extern WorldGrid G_dynaGrid[];
extern void OmniKeyLock_UpdateLockColor__FP4Moby(Moby *self);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ OmniKeyLockItem *ConstructItem(OmniKeyLockItem *item)
{
    if (item != 0) {
        item->vtbl = _vt$14EffectCallback;
        item->next = 0;
        item->vtbl = _vt$15OmniKeyLockItem;
        item->target = 0;
    }
    return item;
}

static __inline__ void AddToGrid(GridLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

int OmniKeyLock_Init__FP4Moby(Moby *self)
{
    LockState *state = self->state;
    LockParams *params = self->params;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;
    int bit;

    ConstructItem(&state->item);
    if (params->controller == 0) {
        return 0;
    }
    if (g_moby_firstInit) {
        state->unlocked = 0;
    }
    if (state->unlocked) {
        Moby *controller = params->controller;

        controller->mode = 2;
        controller->flags |= 0x10;
        self->mode = 6;
    }
    self->drawDistance = params->drawDistance;
    self->updateDistance = params->updateDistance;
    state->moby = 0;
    OmniKeyLock_UpdateLockColor__FP4Moby(self);

    state->link.kind = 2;
    state->link.handle = 0xFFFF;
    state->link.owner = self;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->unk_0C != 0) {
        attributes |= 0x80;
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
    bit = (self->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(&state->link, &min, &max, attributes, IsLarge(&min, &max));
    }
    return 1;
}
