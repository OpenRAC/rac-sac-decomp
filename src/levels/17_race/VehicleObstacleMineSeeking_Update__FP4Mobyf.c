/* VehicleObstacleMineSeeking_Update__FP4Mobyf -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swings a seeking mine around its anchor, moves its target position along and
 * refreshes its world grid entry. A mine that is hidden, or whose section cannot
 * be hit, only updates its explosion and the attributes of that entry.
 * Adapted from rac-sac-decomp src/levels/15_highstakes/HenchbotHS_Moved__FP4Moby.c
 * and src/levels/shared/Lvl07Platform_Moved__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float height;                   /* 0x3C */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x13];
    unsigned char group;            /* 0x7B */
} Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00, 0xFFFF when it is in no grid */
    char pad_02;
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGridBoundedEntry {
    char pad_00[8];
    unsigned short attributes;      /* 0x08 */
    char pad_0A[6];
} WorldGridBoundedEntry;

typedef struct WorldGrid {
    char pad_00[0x64];
    WorldGridBoundedEntry *entries; /* 0x64 */
} WorldGrid;

/* A point on the unit circle and the rotation applied to it on every step. */
typedef struct Swing {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
} Swing;

typedef struct MineState {
    VEC3 targetPos;                 /* 0x00 */
    WorldGridIntersectResult entry; /* 0x0C */
    Swing swing;                    /* 0x14 */
    VEC3 anchor;                    /* 0x24 */
} MineState;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *entry, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern void VehicleObstacleMineShared_ExplosionUpdate__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos);
extern int VehicleObstacleMineShared_Detonate__FP4MobyPC4VEC3b(Moby *self, const VEC3 *pos, int force);
extern void VehicleObstacleMineSeeking_BlowUp__FP4Moby(Moby *self);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if ((moby->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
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

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void AdvanceSwing(Swing *swing)
{
    float x = swing->x;
    float y = swing->y;
    float c = swing->stepCos;
    float s = swing->stepSin;

    swing->x = c * x - s * y;
    swing->y = c * y + s * x;
}

static __inline__ void RemoveFromGrid(WorldGrid *grid, WorldGridIntersectResult *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

static __inline__ void RemoveEntry(WorldGridIntersectResult *entry)
{
    RemoveFromGrid(&G_dynaGrid[entry->grid], entry);
}

static __inline__ void AddEntry(WorldGridIntersectResult *entry, const VEC3 *min, const VEC3 *max,
                                unsigned int attributes, int grid)
{
    RemoveEntry(entry);
    entry->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], entry, min,
                                                                     max, attributes);
}

static __inline__ void UpdateEntry(WorldGridIntersectResult *entry, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, entry->owner))
        AddEntry(entry, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveEntry(entry);
}

static __inline__ void SetEntryAttributes(WorldGridIntersectResult *entry, unsigned int attributes)
{
    if (entry->index != 0xFFFF) {
        WorldGridBoundedEntry *entries = G_dynaGrid[entry->grid].entries;

        if (entries != 0) {
            WorldGridBoundedEntry *bounded = entries + entry->index;

            bounded->attributes = attributes;
        }
    }
}

void VehicleObstacleMineSeeking_Update__FP4Mobyf(Moby *self, float dt)
{
    MineState *state = self->state;
    unsigned int attributes = GetFormAttributes(self);
    int collidable = VehicleSection_IsGroupCollidable__Fi(self->group);
    int hidden = self->flags & 8;

    if (hidden || !collidable) {
        attributes |= 8;
        if (hidden)
            VehicleObstacleMineShared_ExplosionUpdate__FP4MobyPC4VEC3(self, &state->targetPos);
        SetEntryAttributes(&state->entry, attributes);
    } else if (VehicleObstacleMineShared_Detonate__FP4MobyPC4VEC3b(self, &state->targetPos, 0)) {
        VehicleObstacleMineSeeking_BlowUp__FP4Moby(self);
    } else {
        VEC3 previous;
        VEC3 moved;

        AdvanceSwing(&state->swing);
        Vec3Copy(&previous, &self->pos);
        Vec3AddScaled(&self->pos, &state->anchor, &self->right, state->swing.y);
        Vec3Sub(&moved, &self->pos, &previous);
        Vec3Add(&state->targetPos, &state->targetPos, &moved);
        UpdateEntry(&state->entry, attributes);
    }
}
