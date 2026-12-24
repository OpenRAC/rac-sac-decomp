/* HideObject_Init__FP4Moby -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises an object the player can hide in: finds the settings for its
 * model, resets its motion, sets the sines and cosines of its angle limits and
 * adds its collision box to one of two dynamic grids, chosen by the size of the box.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct ModelRecord {
    char pad_00[0xC];
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    char pad_18[8];
    int modelId;                            /* 0x20 */
    char pad_24[0x10];
} ModelRecord;

typedef struct MobyType {
    char pad_00[4];
    ModelRecord *records;                   /* 0x04 */
    char pad_08[0x43];
    unsigned char gridKind;                 /* 0x4B */
} MobyType;

typedef struct HideObjectConfig {
    int modelId;                            /* 0x00 */
    char pad_04[0x3C];
} HideObjectConfig;

typedef struct Moby Moby;

typedef struct GridLink {
    unsigned short cell;                    /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char gridIndex;                /* 0x03 */
    Moby *owner;                            /* 0x04 */
} GridLink;

typedef struct HideObjectState {
    GridLink link;                          /* 0x00 */
    HideObjectConfig *config;               /* 0x08 */
    int field_0C;                           /* 0x0C */
    VEC3 offset;                            /* 0x10 */
    float sinFacing;                        /* 0x1C */
    float cosFacing;                        /* 0x20 */
    float sinTilt;                          /* 0x24 */
    float cosTilt;                          /* 0x28 */
} HideObjectState;

typedef struct HideObjectParams {
    int enabled;                            /* 0x00 */
} HideObjectParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    HideObjectParams *params;               /* 0x54 */
    HideObjectState *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

#define PI 3.14159274f

extern HideObjectConfig D_L01_002AC120[4];
extern int D_L01_0026BB7C;
extern WorldGrid G_dynaGrid[];
extern float cosf(float x);
extern float sqrtf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridLink *link, const VEC3 *min, const VEC3 *max, unsigned int flags);

static __inline__ void AddToGrid(GridLink *link, VEC3 *min, VEC3 *max, unsigned int flags, int index)
{
    link->gridIndex = index;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[index], link, min, max, flags);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ int FindConfig(Moby *self, HideObjectState *state)
{
    unsigned int i;
    int modelId;

    state->config = 0;
    modelId = self->type->records[self->form].modelId;
    for (i = 0; i < 4; i++) {
        if (D_L01_002AC120[i].modelId == modelId) {
            state->config = &D_L01_002AC120[i];
            if (i == 2)
                self->flags |= 0x1000;
            break;
        }
    }
    return state->config != 0;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    *sine = s;
    *cosine = c;
}

int HideObject_Init__FP4Moby(Moby *self)
{
    HideObjectState *state = self->state;
    ModelRecord *record;
    VEC3 min;
    VEC3 max;
    unsigned int flags;
    int bit;

    if (self->params->enabled == 0 || !FindConfig(self, state))
        return 0;
    state->field_0C = 0;
    state->offset.x = 0.0f;
    state->offset.y = 0.0f;
    state->offset.z = 0.0f;
    D_L01_0026BB7C = 0;
    SinCos(PI, &state->sinFacing, &state->cosFacing);
    SinCos(0.1f, &state->sinTilt, &state->cosTilt);
    state->link.kind = 2;
    state->link.cell = 0xFFFF;
    state->link.owner = self;
    record = &self->type->records[self->form];
    flags = (self->flags & 0x1420) | 1;
    if (record->field_0C != 0)
        flags |= 0x80;
    if (record->field_10 != 0)
        flags |= 0x100;
    if (record->field_14 != 0)
        flags |= 0x200;
    if (self->type->gridKind == 1)
        flags |= 0x800;
    bit = (self->flags >> 3) & 1;
    if (bit != 0)
        flags |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self))
        AddToGrid(&state->link, &min, &max, flags, IsLarge(&min, &max));
    return 1;
}
