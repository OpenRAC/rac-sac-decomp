/* VehicleObstacle_Init__FP4Moby -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets an obstacle up: finds the table row of its form, builds its three triggers and
 * its flat axes, enters it in the dynamic world grid and sets its mode to 0.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Trigger {
    int unk_00;                     /* 0x00 */
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    unsigned int door;              /* 0x84 */
    unsigned char shape;            /* 0x88 */
} Trigger;

/* One row of the table that describes the kinds of obstacle. */
typedef struct ObstacleConfig {
    unsigned int id;                /* 0x00 */
    int reaction;                   /* 0x04 */
    unsigned char shape;            /* 0x08 */
    VEC3 offset;                    /* 0x0C */
    VEC3 bodySize;                  /* 0x18 */
    VEC3 innerSize;                 /* 0x24 */
    VEC3 reactionSize;              /* 0x30 */
    int unk_3C;                     /* 0x3C */
} ObstacleConfig;

typedef struct ObstacleAxis {
    VEC2 direction;                 /* 0x00 */
    float length;                   /* 0x08 */
} ObstacleAxis;

/* The obstacle's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridIntersectResult;

typedef struct ObstacleState {
    VEC3 origin;                    /* 0x00 */
    ObstacleConfig *config;         /* 0x0C */
    Trigger body;                   /* 0x10 */
    Trigger inner;                  /* 0x9C */
    Trigger reaction;               /* 0x128 */
    WorldGridIntersectResult link;  /* 0x1B4 */
    VEC2 forward;                   /* 0x1BC */
    ObstacleAxis side;              /* 0x1C4 */
    ObstacleAxis front;             /* 0x1D0 */
    VEC3 targetPos;                 /* 0x1DC */
} ObstacleState;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef union MobyFlags {
    unsigned int word;
    struct {
        unsigned int unk_00 : 3;
        unsigned int seeThrough : 1;
        unsigned int unk_04 : 6;
        unsigned int untargetable : 1;
        unsigned int unk_0B : 21;
    } bits;
} MobyFlags;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    char pad_54[4];
    ObstacleState *state;           /* 0x58 */
    char pad_5C[8];
    MobyFlags flags;                /* 0x64 */
    char pad_68[0x13];
    unsigned char section;          /* 0x7B */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags.word & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, moby->flags.bits.seeThrough);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitStatic(WorldGridIntersectResult *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->cell = 0xFFFF;
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

/* The table of the obstacle kinds. */
extern ObstacleConfig D_L08_002250A0[49];
extern float sqrtf(float x);
extern void VehicleObstacle_SetupTrigger__FP4MobyP7TriggerPC4VEC3(Moby *self, Trigger *trigger,
                                                                  const VEC3 *size);
extern int VehicleObstacle_IsTargetable__FP4Moby(Moby *self);

/* Flat direction of a matrix row; returns the row's flat length. */
static __inline__ float FlatNormalize(VEC2 *out, const VEC4 *row)
{
    float length = sqrtf(row->x * row->x + row->z * row->z);
    float scale = 1.0f / length;

    out->x = scale * row->x;
    out->y = scale * row->z;
    return length;
}

static __inline__ void SetupTriggers(Moby *self)
{
    ObstacleState *state = self->state;

    VehicleObstacle_SetupTrigger__FP4MobyP7TriggerPC4VEC3(self, &state->body,
                                                          &state->config->bodySize);
    VehicleObstacle_SetupTrigger__FP4MobyP7TriggerPC4VEC3(self, &state->inner,
                                                          &state->config->innerSize);
    VehicleObstacle_SetupTrigger__FP4MobyP7TriggerPC4VEC3(self, &state->reaction,
                                                          &state->config->reactionSize);
    state->side.length = FlatNormalize(&state->side.direction, &state->inner.localToWorld.row[0]);
    state->front.length = FlatNormalize(&state->front.direction, &state->inner.localToWorld.row[2]);
}

int VehicleObstacle_Init__FP4Moby(Moby *self)
{
    ObstacleState *state;
    ObstacleConfig *end;
    unsigned int id;

    if (self->section == 0)
        return 0;
    state = self->state;
    id = self->type->forms[self->form].id;
    end = &D_L08_002250A0[49];
    state->config = D_L08_002250A0;
    while (state->config->id != id) {
        state->config++;
        if (state->config == end)
            return 0;
    }
    SetupTriggers(self);
    FlatNormalize(&state->forward, &self->matrix.row[2]);
    InitStatic(&state->link, self);
    self->flags.bits.untargetable = VehicleObstacle_IsTargetable__FP4Moby(self) ^ 1;
    AddStatic(&state->link, GetCollisionAttributes(self));
    self->mode = 0;
    self->flags.word |= 0x4000000;
    self->flags.word &= ~0x2000000;
    return 1;
}
