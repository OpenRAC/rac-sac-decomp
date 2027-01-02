/* VehicleFormation_Init__FP4Moby -- 276 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a formation of enemy vehicles: hides it in the challenge without enemies,
 * turns its times into frames and starts it when it is the current one.
 */

typedef struct ApeObj ApeObj;

typedef struct FormationParams {
    char pad_00[4];
    float pauseTime;                        /* 0x04 */
    float unk_08;                           /* 0x08 */
    char pad_0C[1];
    unsigned char kind;                     /* 0x0D */
} FormationParams;

typedef struct FormationState {
    char pad_00[0x18];
    int unk_18;                             /* 0x18 */
} FormationState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
    char pad_47[5];
    ApeObj *object;                         /* 0x4C */
    char pad_50[4];
    FormationParams *params;                /* 0x54 */
    FormationState *state;                  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct MobyRef {
    Moby *moby;                             /* 0x00 */
} MobyRef;

extern MobyRef D_L08_001F06C4;
extern int D_L08_001F06D0;
extern int D_L08_001F06D4;

extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern float VehicleEnemy_GetPauseTimeModifier__Fv(void);
extern void VehicleFormation_Activate__FP4Moby(Moby *moby);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void SetVisible(Moby *moby, int visible)
{
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, visible, 0);
    }
}

static __inline__ void Deactivate(Moby *moby)
{
    moby->phase = 0;
    moby->flags |= 0x10;
}

int VehicleFormation_Init__FP4Moby(Moby *moby)
{
    FormationParams *params;

    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 2) {
        SetVisible(moby, 0);
        return -1;
    }
    SetVisible(moby, 1);
    params = moby->params;
    if (params->kind >= 3) {
        return 0;
    }
    Deactivate(moby);
    moby->state->unk_18 = 0;
    params->unk_08 = (int)(params->unk_08 * 25.0f);
    params->pauseTime = (int)(params->pauseTime * 25.0f) * VehicleEnemy_GetPauseTimeModifier__Fv();
    if (moby == D_L08_001F06C4.moby) {
        D_L08_001F06D0 = D_L08_001F06D4;
        VehicleFormation_Activate__FP4Moby(moby);
    }
    return 1;
}
