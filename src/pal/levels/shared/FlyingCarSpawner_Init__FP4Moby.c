/* FlyingCarSpawner_Init__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives the spawner its part of the shared lane arrays, builds its lanes, squares
 * its range, scales its speed and turns its fade setting into a step. Does nothing
 * when the shared switch in front of the arrays is set.
 */

typedef struct Cubic3D {
    float coef[12];
} Cubic3D;

typedef struct SpawnerParams {
    char pad_00[0x8];
    float range;                    /* 0x08 */
    char pad_0C[0x4];
    float speed;                    /* 0x10 */
    char pad_14[0x4];
    int fadeStep;                   /* 0x18 */
    char pad_1C[0x18];
    int firstLane;                  /* 0x34 */
} SpawnerParams;

/* The shared arrays all spawners take their lanes from. */
typedef struct LaneArray {
    Cubic3D *lanes;                 /* 0x00 */
} LaneArray;

typedef struct LaneFlagArray {
    unsigned char *flags;           /* 0x00 */
} LaneFlagArray;

typedef struct LaneCarArray {
    char *cars;                     /* 0x00 */
} LaneCarArray;

typedef struct SpawnerState {
    unsigned int unk_00;            /* 0x00 */
    int unk_04;                     /* 0x04 */
    char pad_08[0x4C];
    Cubic3D *lanes;                 /* 0x54 */
    unsigned char *laneFlags;       /* 0x58 */
    char *laneCars;                 /* 0x5C */
    unsigned char enabled;          /* 0x60 */
} SpawnerState;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    SpawnerParams *params;          /* 0x54 */
    SpawnerState *state;            /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern unsigned char D_L01_0026B8E8;
extern LaneArray D_L01_0026B8EC;
extern LaneFlagArray D_L01_0026B8F0;
extern LaneCarArray D_L01_0026B8F4;

extern void FlyingCarSpawner_InitCurve__FP4Moby(Moby *moby);
extern void FlyingCarSapwner_InitForms__FP4Moby(Moby *moby);
extern void FlyingCarSpawner_Tweaker_Add__FP4Moby(Moby *moby);
extern void FlyingCarSpawner_Debug_Init__FP4Moby(Moby *moby);

int FlyingCarSpawner_Init__FP4Moby(Moby *self)
{
    SpawnerParams *params;
    SpawnerState *state;

    if (D_L01_0026B8E8)
        return 0;
    params = self->params;
    state = self->state;
    state->lanes = &D_L01_0026B8EC.lanes[params->firstLane];
    state->laneFlags = &D_L01_0026B8F0.flags[params->firstLane];
    state->laneCars = &D_L01_0026B8F4.cars[params->firstLane];
    FlyingCarSpawner_InitCurve__FP4Moby(self);
    state->unk_00 = (char *)self - (char *)self->type->mobys;
    state->unk_04 = (char *)self - (char *)self->type->mobys;
    params->range *= params->range;
    params->speed *= 1.0f / 25.0f;
    params->fadeStep = 255.0f / params->fadeStep;
    FlyingCarSapwner_InitForms__FP4Moby(self);
    FlyingCarSpawner_Tweaker_Add__FP4Moby(self);
    FlyingCarSpawner_Debug_Init__FP4Moby(self);
    self->flags |= 0x20;
    state->enabled = 1;
    return 1;
}
