/* Lvl08SpikeWall_Initialize__FP4Moby -- 2404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the wall of spikes between the two points of its path: places the wall object
 * on the ground halfway, turned along the path and scaled to its length, then plants a
 * row of large spikes at regular steps and a number of random ones around the line,
 * smaller the farther they stand from it. When an actor cannot be made all spikes are
 * removed again. A wall that starts raised is entered into the collision grid.
 * The retail code also clears the side offset of a random spike before the loop that
 * sets it, and subtracts and adds the lower bound of zero when it picks the place of
 * that spike along the line.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A matrix row seen as a vector of three. */
#define ROW(moby, index) ((VEC3 *)&(moby)->matrix.row[index])

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct ApeObj ApeObj;

typedef struct ApeAssetVtbl {
    char pad_00[0x50];
    short createDelta;              /* 0x50 */
    short createIndex;              /* 0x52 */
    ApeObj *(*create)(void *self, int kind); /* 0x54 */
} ApeAssetVtbl;

typedef struct ApeAsset {
    char pad_00[0xC];
    ApeAssetVtbl *vtbl;             /* 0x0C */
} ApeAsset;

typedef struct ApeAssetHandle {
    char pad_00[0x10];
    ApeAsset *asset;                /* 0x10 */
} ApeAssetHandle;

/* A resting object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00, 0xFFFF when not entered */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct ACTOR_Troupe {
    char pad_00[0x1C];
    Moby *owner;                    /* 0x1C */
    const ApeAssetHandle *model;    /* 0x20 */
    int step;                       /* 0x24 */
} ACTOR_Troupe;

typedef struct SpikeActor {
    char pad_00[0x50];
    ApeObj *object;                 /* 0x50 */
} SpikeActor;

typedef struct BaseActor {
    char pad_00[0x30];
    ApeObj *object;                 /* 0x30 */
} BaseActor;

typedef struct SpikeWallState {
    WorldGridIntersectResult link;  /* 0x00 */
    ACTOR_Troupe wall;              /* 0x08 */
    ACTOR_Troupe spikes;            /* 0x30 */
} SpikeWallState;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
} Curve;

typedef struct SpikeWallParams {
    Curve *path;                    /* 0x00 */
} SpikeWallParams;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_UpVector;
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *hit, CollSurfaceInfo *info, const VEC3 *pos, float length, int mask, int flags);
extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, ACTOR_Troupe *troupe, int count);
extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(ACTOR_Troupe *troupe);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int children);
extern int SpikeActor_Set__FP10SpikeActorP9BaseActorP4VEC3fb(SpikeActor *spike, BaseActor *base, VEC3 *pos, float scale, int raised);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_ScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *v, float scale)
{
    out->x = a->x + v->x * scale;
    out->y = a->y + v->y * scale;
    out->z = a->z + v->z * scale;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void VEC_Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float VEC_LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Returns the length the vector had; one too short is left alone and gives zero. */
static __inline__ float VEC_NormalizeLength(VEC3 *v)
{
    float lengthSquared = VEC_LengthSquared(v);
    float length;

    if (lengthSquared < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(lengthSquared);
    VEC_Scale(v, 1.0f / length);
    return length;
}

static __inline__ void VEC_Normalize(VEC3 *v)
{
    float lengthSquared = VEC_LengthSquared(v);

    if (lengthSquared < 9.53674316e-07f)
        return;
    VEC_Scale(v, 1.0f / sqrtf(lengthSquared));
}

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return range * RandomUnit() + low;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void AddFlatScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->z += v->z * scale;
}

/* Makes a drawing object from the loaded model. */
static __inline__ ApeObj *CreateObject(const ApeAssetHandle *model)
{
    ApeAsset *asset = model->asset;

    return asset->vtbl->create((char *)asset + asset->vtbl->createDelta, 5);
}

static __inline__ void ClearSpikes(SpikeWallState *state)
{
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(&state->wall);
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(&state->spikes);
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

static __inline__ void InsertBounded(WorldGridIntersectResult *link, const VEC3 *min,
                                 const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link,
        min, max, attributes);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddBounded(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertBounded(link, &min, &max, attributes, SelectGrid(&min, &max));
}

void Lvl08SpikeWall_Initialize__FP4Moby(Moby *self)
{
    SpikeWallParams *params = self->params;
    SpikeWallState *state = self->state;
    const VEC4 *points = params->path->points;
    VEC3 direction;
    CollSurfaceInfo info;
    VEC3 pos;
    float hit;
    float length;
    float wallScale;
    float inverse;
    float width;
    unsigned int count;
    unsigned int total;
    unsigned int i;
    unsigned int j;

    VEC_Subtract(&direction, (const VEC3 *)&points[1], (const VEC3 *)&points[0]);
    length = VEC_NormalizeLength(&direction);
    VEC_ScaleAdd(ROW(self, 3), (const VEC3 *)&points[0], &direction, length * 0.5f);
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&hit, &info, ROW(self, 3), 30.0f, 0x228, 0x200))
        self->matrix.row[3].y -= hit;
    VEC_Copy(ROW(self, 0), &direction);
    VEC_Normalize(ROW(self, 0));
    VEC_Cross(ROW(self, 2), ROW(self, 0), &G_UpVector);
    VEC_Normalize(ROW(self, 2));
    VEC_Cross(ROW(self, 1), ROW(self, 2), ROW(self, 0));
    wallScale = length + 1.5f;
    inverse = 1.0f / wallScale;
    VEC_Scale(ROW(self, 0), wallScale);
    VEC_Scale(ROW(self, 1), wallScale);
    VEC_Scale(ROW(self, 2), wallScale);
    self->flags |= 0x20;

    count = length / 1.5f;
    total = length + count;
    for (i = 0; i < count; i++) {
        SpikeActor *spike;
        BaseActor *base;
        int spikeEmitted = 0;
        int baseEmitted = 0;

        spike = ACTOR_Emit__FPiP12ACTOR_Troupei(&spikeEmitted, &state->wall, 1);
        if (spikeEmitted == 0) {
            ClearSpikes(state);
            return;
        }
        spike->object = CreateObject(state->wall.model);
        SetVisible__6ApeObjbT1(spike->object, 1, 0);
        base = ACTOR_Emit__FPiP12ACTOR_Troupei(&baseEmitted, &state->spikes, 1);
        if (baseEmitted == 0) {
            ClearSpikes(state);
            return;
        }
        base->object = CreateObject(state->spikes.model);
        SetVisible__6ApeObjbT1(base->object, 1, 0);
        VEC_ScaleAdd(&pos, (const VEC3 *)&points[0], &direction, i * 1.5f + 0.75f);
        SpikeActor_Set__FP10SpikeActorP9BaseActorP4VEC3fb(spike, base, &pos, 1.0f, self->mode == 1);
    }

    width = length * 0.17f;
    for (j = count; j < total; j++) {
        SpikeActor *spike;
        BaseActor *base;
        int spikeEmitted = 0;
        int baseEmitted = 0;

        spike = ACTOR_Emit__FPiP12ACTOR_Troupei(&spikeEmitted, &state->wall, 1);
        if (spikeEmitted == 0) {
            ClearSpikes(state);
            return;
        }
        spike->object = CreateObject(state->wall.model);
        SetVisible__6ApeObjbT1(spike->object, 1, 0);
        base = ACTOR_Emit__FPiP12ACTOR_Troupei(&baseEmitted, &state->spikes, 1);
        if (baseEmitted == 0) {
            ClearSpikes(state);
            return;
        }
        base->object = CreateObject(state->spikes.model);
        SetVisible__6ApeObjbT1(base->object, 1, 0);
        {
            float offset = 0.0f;
            float side;
            float scale;

            do {
                float smallest;

                VEC_ScaleAdd(&pos, (const VEC3 *)&points[0], &direction, RandomFloat(0.0f, length));
                smallest = 0.4f;
                side = RandomFloat(smallest, 1.0f);
                offset = rand() & 1 ? side * width : side * -width;
                scale = Lerp(1.0f, smallest, fabsf(offset) / width);
                AddFlatScaled(&pos, ROW(self, 2), inverse * offset);
            } while (!SpikeActor_Set__FP10SpikeActorP9BaseActorP4VEC3fb(spike, base, &pos, scale, self->mode == 1));
        }
    }
    if (self->mode == 1)
        AddBounded(&state->link, 0x90);
}
