/* Level01Door_Move__FP4Mobyf -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Slides a museum door sideways by the given distance, at most three units from
 * its closed position, updates its place in the dynamic world grid and moves the
 * opposite door leaf the other way.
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
    void *pair;                         /* 0x18 */
} DoorState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    void *params;                         /* 0x54 */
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

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void RemoveFromGrid(WorldGrid *grid, GridEntry *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

static __inline__ void RemoveEntry(GridEntry *entry)
{
    RemoveFromGrid(&G_dynaGrid[entry->grid], entry);
}

static __inline__ void AddEntry(GridEntry *entry, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    RemoveEntry(entry);
    entry->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], entry, min, max, attributes);
}

static __inline__ void AddScaled(VEC3 *position, const VEC3 *direction, float scale)
{
    position->x += direction->x * scale;
    position->y += direction->y * scale;
    position->z += direction->z * scale;
}

void Level01Door_Move__FP4Mobyf(Moby *self, float distance)
{
    DoorState *state = self->state;
    float previous = state->offset;
    float delta;
    const MobyForm *shape;
    unsigned int base;
    unsigned int attributes;
    unsigned int solid;
    VEC3 min;
    VEC3 max;

    state->offset += distance;
    if (state->offset < 0.0f) {
        state->offset = 0.0f;
    } else if (state->offset > 3.0f) {
        state->offset = 3.0f;
    }
    delta = state->offset - previous;
    AddScaled(&self->matrix.pos, &self->matrix.right, delta);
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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, state->entry.moby)) {
        AddEntry(&state->entry, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        RemoveEntry(&state->entry);
    }
    AddScaled(&state->otherDoor->matrix.pos, &self->matrix.right, -delta);
    MOBY_Moved__FP4Moby(state->otherDoor);
}
