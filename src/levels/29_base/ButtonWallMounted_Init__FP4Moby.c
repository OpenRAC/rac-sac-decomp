/* ButtonWallMounted_Init__FP4Moby -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the button's settings, resets its state, colour and camera values and
 * adds it to the small or large dynamic grid. Returns 0 on bad settings.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct {
    unsigned short index; /* 0x00 */
    unsigned char kind;   /* 0x02 */
    unsigned char grid;   /* 0x03 */
    Moby *owner;          /* 0x04 */
} WorldGridIntersectResult;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    char pad_00[0xC];
    int field_0C; /* 0x0C */
    int field_10; /* 0x10 */
    int field_14; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B; /* 0x4B */
} MobyType;

typedef struct {
    void *trigger;            /* 0x00 */
    unsigned char checkAlert; /* 0x04 */
    Moby *alert;              /* 0x08 */
} ButtonParams;

typedef struct {
    int pushed;                    /* 0x00 */
    float pushLocation[4];         /* 0x04 */
    float cameraDistance;          /* 0x14 */
    float cameraAzimuth;           /* 0x18 */
    float cameraHeight;            /* 0x1C */
    WorldGridIntersectResult link; /* 0x20 */
} ButtonState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;       /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    ButtonParams *params; /* 0x54 */
    ButtonState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;   /* 0x64 */
    char pad_68[4];
    unsigned int color;   /* 0x6C */
};

extern WorldGrid G_dynaGrid[];

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid,
    WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void ButtonWallMounted_SetFormPushLocation__FP4Moby(Moby *self);

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float width = max->x - min->x;
    float depth = max->z - min->z;

    if (width > 8.0f || depth > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
                                 unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void LinkToGrid(WorldGridIntersectResult *link, Moby *owner)
{
    MobyType *type;
    MobyForm *form;
    unsigned int base;
    unsigned int attributes;
    VEC3 min;
    VEC3 max;

    link->owner = owner;
    link->kind = 2;
    link->index = 0xFFFF;
    type = owner->type;
    form = &type->forms[owner->form];
    base = owner->flags & 0x1420;
    if (form->field_0C != 0) {
        attributes = base | 0x81;
    } else {
        attributes = base | 1;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((owner->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

int ButtonWallMounted_Init__FP4Moby(Moby *self)
{
    ButtonParams *params = self->params;
    ButtonState *state = self->state;

    if (params->trigger == 0 || (params->checkAlert && params->alert == 0)) {
        return 0;
    }
    self->mode = 0;
    self->color = 0xFF0000FF;
    state->pushed = 0;
    ButtonWallMounted_SetFormPushLocation__FP4Moby(self);
    state->cameraDistance = 2.0f;
    state->cameraAzimuth = -0.4f;
    state->cameraHeight = 0.3f;
    LinkToGrid(&state->link, self);
    return 1;
}
