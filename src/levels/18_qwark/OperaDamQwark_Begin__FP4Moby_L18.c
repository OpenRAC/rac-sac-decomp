/* OperaDamQwark_Begin__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the dam Qwark solid and visible, adds him to the dynamic grid and makes
 * him a target.
 */

typedef struct VEC3 { float x, y, z, w; } VEC3;
typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0xC];
    int collision_0C;           /* 0x0C */
    int collision_10;           /* 0x10 */
    int collision_14;           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char category;     /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    char pad_00[0xF];
    unsigned char grid;         /* 0x0F */
    const Moby *owner;          /* 0x10 */
    void *previous;             /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct QwarkState {
    WorldGridTransientLink link; /* 0x00 */
    char pad_18[0x20];
    int target;                 /* 0x38 */
} QwarkState;

typedef struct ControllerState {
    char pad_000[0x18C];
    int target;                 /* 0x18C */
} ControllerState;

typedef struct Controller {
    char pad_00[0x58];
    ControllerState *state;     /* 0x58 */
} Controller;

typedef struct QwarkParams {
    Controller *controller;     /* 0x00 */
} QwarkParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0xF];
    QwarkParams *params;        /* 0x54 */
    QwarkState *state;          /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
};

extern WorldGrid G_dynaGrid[];

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int ENEMYTARGET_AddTarget__FP4Moby(Moby *moby);

static __inline__ int NeedsLargeGrid(const VEC3 *min, const VEC3 *max)
{
    float width = max->x - min->x;
    float depth = max->z - min->z;

    if (width > 8.0f || depth > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ unsigned int GridAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int flags = moby->flags;
    unsigned int base = flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->collision_0C != 0 ? 0x80 : 0);
    if (form->collision_10 != 0) {
        attributes |= 0x100;
    }
    if (form->collision_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if ((flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void UpdateGrid(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, NeedsLargeGrid(&min, &max));
    }
}

void OperaDamQwark_Begin__FP4Moby(Moby *self)
{
    QwarkState *state = self->state;
    QwarkParams *params = self->params;
    int target;

    self->flags &= ~0x20;
    self->flags &= ~0x10;
    UpdateGrid(&state->link, GridAttributes(self) | 0x1010);

    target = ENEMYTARGET_AddTarget__FP4Moby(self);
    state->target = target;
    params->controller->state->target = target;
}
