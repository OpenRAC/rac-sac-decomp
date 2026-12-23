/* Level05Elevator_Init__FP4Moby -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the elevator's moby and trigger links, places it at the bottom or
 * the top of its shaft depending on the continue point, and registers it with
 * the dynamic world grid that suits its size.
 *
 * Adapted from rac-sac-decomp src/levels/22_graveyard/Level08Elevator_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    char pad_00[0xC];
    int unk_0C;               /* 0x0C */
    int unk_10;               /* 0x10 */
    int unk_14;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;          /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;     /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const Moby *owner;                        /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    WorldGridTransientLink link;  /* 0x00 */
    unsigned char unk_18;         /* 0x18 */
    int sound;                    /* 0x1C */
} ElevatorState;

typedef struct {
    int moby;                 /* 0x00 */
    int trigger;              /* 0x04 */
} ElevatorParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                 /* 0x30 */
    char pad_3C[4];
    MobyType *type;           /* 0x40 */
    unsigned char form;       /* 0x44 */
    unsigned char mode;       /* 0x45 */
    unsigned char phase;      /* 0x46 */
    char pad_47[0xD];
    ElevatorParams *params;   /* 0x54 */
    ElevatorState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;       /* 0x64 */
};

extern WorldGrid G_dynaGrid[];
extern int G_invalidSoundHandle;
extern int MOBY_InitMobyLink__FP8MobyLinkb(int *link, int allowMissing);
extern int MOBY_InitTriggerLink__FP11TriggerLink(int *link);
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *a, unsigned char *index);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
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

static __inline__ void RegisterInGrid(WorldGridTransientLink *link, Moby *self)
{
    VEC3 min;
    VEC3 max;
    MobyForm *form;
    unsigned int attributes;
    int bit;

    link->kind = 2;
    link->owner = self;
    link->previous = 0;
    link->next = 0;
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
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

int Level05Elevator_Init__FP4Moby(Moby *self)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;
    MATRIX4 matrix;
    unsigned char index;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    if (LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, 0, &index) && index == 0) {
        self->phase = 0;
        self->pos.y = -17.37f;
    } else {
        self->phase = 2;
        self->pos.y = -0.66f;
    }
    RegisterInGrid(&state->link, self);
    state->unk_18 = 0;
    state->sound = G_invalidSoundHandle;
    return 1;
}
