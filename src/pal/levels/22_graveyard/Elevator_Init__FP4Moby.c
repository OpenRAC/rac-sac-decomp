/* Elevator_Init__FP4Moby -- 568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks the elevator's links, finds its sound, turns its seconds per unit
 * of distance into a rate per frame along its two-point path and registers
 * its bounds in the near or far dynamic grid.
 */

typedef struct { float x, y, z, w; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;           /* 0x4B */
} MobyType;

typedef struct Path {
    char pad_00[4];
    VEC3 *points;                   /* 0x04 */
} Path;

typedef struct ElevatorParams {
    Path *path;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
    char pad_0C[2];
    unsigned char unk_0E;           /* 0x0E */
    char pad_0F[1];
    float rate;                     /* 0x10: seconds per unit of distance, then the rate per frame */
    char pad_14[0xC];
    unsigned int soundBank;         /* 0x20 */
    unsigned int soundId;           /* 0x24 */
} ElevatorParams;

typedef struct Moby Moby;

typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    Moby *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct ElevatorState {
    WorldGridIntersectResult link;  /* 0x00 */
    float time;                     /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
    unsigned char unk_0D;           /* 0x0D */
    char pad_0E[6];
    SOUND_ASSET_HANDLE sound;       /* 0x14 */
} ElevatorState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[1];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    ElevatorParams *params;         /* 0x54 */
    ElevatorState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];

extern float sqrtf(float x);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ void InitLink(WorldGridIntersectResult *link, Moby *owner, int kind)
{
    link->index = 0xFFFF;
    link->kind = kind;
    link->owner = owner;
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void AddBounds(Moby *self, WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self) != 0) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

int Elevator_Init__FP4Moby(Moby *self)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;
    MobyForm *form;
    unsigned int base;
    unsigned int attributes;
    float frames;

    if (params->path == 0) {
        return 0;
    }
    if (params->unk_0E != 0) {
        if (params->unk_04 == 0) {
            return 0;
        }
        if (params->unk_08 == 0) {
            return 0;
        }
    }
    state->time = 0.0f;
    state->unk_0C = 0;
    state->unk_0D = 0;
    LoadSound(&state->sound, params->soundBank, params->soundId);
    frames = params->rate * Distance(&params->path->points[0], &params->path->points[1]) * 25.0f;
    params->rate = 1.0f / frames;
    self->phase = 1;
    self->target = 0;
    InitLink(&state->link, self, 2);
    form = &self->type->forms[self->form];
    base = self->flags & 0x1420;
    attributes = base | 1;
    if (form->unk_0C != 0) {
        attributes = base | 0x81;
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
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    AddBounds(self, &state->link, attributes);
    return 1;
}
