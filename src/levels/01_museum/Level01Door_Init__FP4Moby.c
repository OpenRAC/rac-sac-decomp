/* Level01Door_Init__FP4Moby -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a sliding museum door: links its triggers, creates the opposite door
 * leaf that belongs to its form and enters the door in the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Lvl07Platform_Moved__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z, w;
} VEC3;

typedef struct MATRIX4 {
    VEC3 right;                             /* 0x00 */
    VEC3 up;                                /* 0x10 */
    VEC3 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solid;                              /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[8];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char collisionMode;            /* 0x4B */
} MobyType;

struct Moby;

typedef struct TriggerLink {
    unsigned int id;
} TriggerLink;

typedef struct DoorParams {
    TriggerLink triggers[3];                /* 0x00 */
} DoorParams;

/* The form of a door and the form of the leaf opposite to it. */
typedef struct DoorPair {
    unsigned int form;                      /* 0x00 */
    unsigned int otherForm;                 /* 0x04 */
    char pad_08[0x18];
} DoorPair;

/* The place of an object in the bounded entries of a grid. */
typedef struct GridEntry {
    unsigned short index;                   /* 0x00, 0xFFFF when it is in no grid */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    struct Moby *moby;                      /* 0x04 */
} GridEntry;

typedef struct DoorState {
    GridEntry entry;                        /* 0x00 */
    float offset;                           /* 0x08 */
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    struct Moby *otherDoor;                 /* 0x14 */
    DoorPair *pair;                         /* 0x18 */
} DoorState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    DoorParams *params;                         /* 0x54 */
    DoorState *state;                       /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
} Moby;

typedef struct WorldGrid {
    char data[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[2];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridEntry *entry, const VEC3 *min, const VEC3 *max, unsigned int attributes);

extern DoorPair D_L01_002AC5A0[2];
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int form, const MATRIX4 *matrix, unsigned char mode);

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void InitEntry(GridEntry *entry, Moby *moby)
{
    entry->moby = moby;
    entry->kind = 2;
    entry->index = 0xFFFF;
}

static __inline__ void AddEntry(GridEntry *entry, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    entry->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], entry, min, max, attributes);
}

int Level01Door_Init__FP4Moby(Moby *self)
{
    DoorState *state = self->state;
    DoorParams *params = self->params;
    unsigned int form;
    unsigned int otherForm;
    unsigned int i;
    const MobyForm *shape;
    unsigned int base;
    unsigned int attributes;
    unsigned int solid;
    VEC3 min;
    VEC3 max;

    state->offset = 0.0f;
    state->unk_0C = 0;
    state->unk_10 = 0;
    self->drawDistance = 50;
    self->updateDistance = 50;
    MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[0]);
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[1])) {
        return 0;
    }
    MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[2]);

    form = self->type->forms[self->form].id;
    otherForm = 0;
    for (i = 0; i < 2; i++) {
        DoorPair *pair = &D_L01_002AC5A0[i];

        if (pair->form == form) {
            otherForm = pair->otherForm;
            state->pair = pair;
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    state->otherDoor = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x69657FF4, otherForm, &self->matrix, 0);
    if (state->otherDoor == 0) {
        return 0;
    }

    self->flags &= ~0x10;
    self->flags &= ~0x20;
    InitEntry(&state->entry, self);
    shape = &self->type->forms[self->form];
    base = self->flags & 0x1420;
    attributes = base | 1;
    solid = base | 0x81;
    if (shape->solid != 0) {
        attributes = solid;
    }
    if (shape->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (shape->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->collisionMode == 1) {
        attributes |= 0x800;
    }
    if (((unsigned int)self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddEntry(&state->entry, &min, &max, attributes, IsLarge(&min, &max));
    }
    return 1;
}
