/* ElectricFloorSwitch_Init__FP4Moby -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises an electric floor switch: adds it to the grid of moving objects and works out
 * the axes and sizes of its lightning from its trigger box. Always returns 1.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* The box in which the switch shocks. */
typedef struct Trigger {
    int field_00;
    VEC3 side;                      /* 0x04 */
    char pad_10[0x14];
    VEC3 front;                     /* 0x24 */
    char pad_30[4];
    VEC3 pos;                       /* 0x34 */
} Trigger;

typedef struct SwitchParams {
    Trigger *trigger;               /* 0x00 */
} SwitchParams;

typedef struct SwitchState {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char large;            /* 0x03 */
    struct Moby *owner;             /* 0x04 */
    unsigned int sound;             /* 0x08 */
    VEC3 front;                     /* 0x0C */
    VEC3 side;                      /* 0x18 */
    float frontLength;              /* 0x24 */
    float sideLength;               /* 0x28 */
    float scrollU;                  /* 0x2C */
    float scrollV;                  /* 0x30 */
} SwitchState;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    SwitchParams *params;           /* 0x54 */
    SwitchState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    char pad_70[6];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
typedef struct InvalidSoundHandle {
    unsigned int value;
} InvalidSoundHandle;

extern InvalidSoundHandle G_invalidSoundHandle;

extern float sqrtf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, SwitchState *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void AddToGrid(SwitchState *link, VEC3 *min, VEC3 *max, unsigned int attributes, int large)
{
    link->large = large;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[large], link, min, max, attributes);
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

/* Writes the unit vector along v and returns the length of v. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float scale = 1.0f / length;

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return length;
}

int ElectricFloorSwitch_Init__FP4Moby(Moby *self)
{
    SwitchState *state = self->state;
    SwitchParams *params = self->params;
    MobyForm *form;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;
    int solid;

    state->kind = 2;
    state->index = 0xFFFF;
    state->owner = self;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->field_0C != 0) {
        attributes |= 0x80;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    solid = (self->flags >> 3) & 1;
    if (solid != 0) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(state, &min, &max, attributes, IsLarge(&min, &max));
    }
    self->drawDistance = 60;
    self->color = 0xFF00FF00;
    self->updateDistance = 60;
    state->frontLength = Normalize(&state->front, &params->trigger->front);
    state->sideLength = Normalize(&state->side, &params->trigger->side);
    state->scrollU = 0.0f;
    state->scrollV = 0.0f;
    state->sound = G_invalidSoundHandle.value;
    return 1;
}
