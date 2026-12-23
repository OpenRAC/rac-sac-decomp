/* Arena5AlertButton_Init__FP4Moby -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the button to its mobys, resets its state, lowers it below its raised
 * height and registers its collision box with the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/22_graveyard/Level08Elevator_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                 /* 0x0C */
    int unk_10;                 /* 0x10 */
    int unk_14;                 /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;       /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ButtonState {
    WorldGridTransientLink link;    /* 0x00 */
    float blend;                    /* 0x18 */
    float raisedHeight;             /* 0x1C */
    int colorIndex;                 /* 0x20 */
    float pulse;                    /* 0x24 */
    float pulseRate;                /* 0x28 */
    MATRIX4 matrix;                 /* 0x2C */
    float angle;                    /* 0x6C */
    unsigned int sound;             /* 0x70 */
} ButtonState;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct ButtonParams {
    MobyLink unk_00;            /* 0x00 */
    MobyLink unk_04;            /* 0x04 */
} ButtonParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[4];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    ButtonParams *params;       /* 0x54 */
    ButtonState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;   /* 0x74 */
};

extern WorldGrid G_dynaGrid[];
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ unsigned int CollisionAttributes(const Moby *self)
{
    MobyForm *form = &self->type->forms[self->form];
    unsigned int attributes = (self->flags & 0x1420) | 1;
    int bit;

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
    return attributes;
}

static __inline__ int GridIndex(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                  unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void AddLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        InsertLink(link, &min, &max, attributes, GridIndex(&min, &max));
    }
}

int Arena5AlertButton_Init__FP4Moby(Moby *self)
{
    ButtonParams *params = self->params;
    ButtonState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_04, 0)) {
        return 0;
    }
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_00, 0)) {
        state->colorIndex = 1;
    } else {
        state->colorIndex = 0;
    }
    state->blend = 0.0f;
    state->raisedHeight = self->pos.y;
    state->pulse = 0.0f;
    state->pulseRate = 0.125f;
    state->angle = 0.0f;
    self->mode = 0;
    self->phase = 0;
    self->pos.y -= 1.0f;
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 0, 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 0);
    state->link.kind = 2;
    state->link.owner = self;
    state->link.previous = 0;
    state->link.next = 0;
    AddLink(&state->link, CollisionAttributes(self));
    return 1;
}
