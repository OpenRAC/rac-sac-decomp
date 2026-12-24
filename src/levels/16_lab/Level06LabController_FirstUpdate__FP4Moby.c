/* Level06LabController_FirstUpdate__FP4Moby -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the lab into the state that belongs to the continue point the player
 * starts from: removes what is already done and spawns the enemies of the route.
 * The retail code tests for continue points 1 and 2 separately and holds the same
 * sequence of operations in both branches; both are kept.
 */

typedef struct ApeObj ApeObj;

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
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    ApeObj *object;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct LabControllerParams {
    char pad_00[8];
    Moby *entryMobys[2];            /* 0x08 */
    char pad_10[0x20];
    Moby *routeBlockers[2];         /* 0x30 */
    char pad_38[0x24];
    Moby *routeTargets[2];          /* 0x5C */
    Moby *routeScreens[2];          /* 0x64 */
    Moby *targetList;               /* 0x6C */
    char pad_70[8];
    Moby *gadgetPickup;             /* 0x78 */
    char pad_7C[0xC];
    Moby *helpText;                 /* 0x88 */
    char pad_8C[8];
    Moby *boltThieves[3];           /* 0x94 */
    char pad_A0[4];
    Moby *startPoint;               /* 0xA4 */
    Moby *gadgetPoint;              /* 0xA8 */
} LabControllerParams;

typedef struct LabControllerState {
    char pad_00[8];
    unsigned int firstSpawners[3];  /* 0x08 */
    unsigned int secondSpawners[4]; /* 0x14 */
    unsigned char route;            /* 0x24 */
    char pad_25[7];
    unsigned char showHelp;         /* 0x2C */
} LabControllerState;

typedef struct HelpTextParams {
    char pad_00[0xE];
    unsigned char enabled;          /* 0x0E */
} HelpTextParams;

typedef struct GadgetPickupParams {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
} GadgetPickupParams;

typedef struct TargetListParams {
    Moby *targets[1];               /* 0x00, as many as the list holds */
} TargetListParams;

extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *id,
                                                    unsigned char *index);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ContinuePoint_Enable__FP4Moby(Moby *point);
extern void ContinuePoint_Disable__FP4Moby(Moby *point);
extern void BoltThief_DestroyMoby__FP4Mobyb(Moby *thief, int flag);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void Spawner_Spawn__FUi(unsigned int spawner);

static __inline__ void HideObject(Moby *moby)
{
    if (moby->object != 0)
        SetVisible__6ApeObjbT1(moby->object, 0, 0);
}

/* Appends a moby to the list kept in the parameters of another one. */
static __inline__ void AddTarget(Moby *list, Moby *target)
{
    ((TargetListParams *)list->params)->targets[list->mode] = target;
    list->mode++;
}

static __inline__ void RemoveEntryMobys(LabControllerParams *params)
{
    MOBY_DestroyMoby__FP4MobybN21(params->entryMobys[0], 1, 1, 1);
    MOBY_DestroyMoby__FP4MobybN21(params->entryMobys[1], 1, 1, 1);
    ((GadgetPickupParams *)params->gadgetPickup->params)->unk_0C = 0;
    MOBY_DestroyMoby__FP4MobybN21(params->gadgetPickup, 1, 1, 1);
}

static __inline__ void RemoveBoltThieves(LabControllerParams *params)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (params->boltThieves[i] != 0 && (params->boltThieves[i]->flags & 1))
            BoltThief_DestroyMoby__FP4Mobyb(params->boltThieves[i], 0);
    }
}

/* Opens the route the player has chosen and spawns its enemies. */
static __inline__ void OpenRoute(LabControllerParams *params, LabControllerState *state)
{
    if (state->route == 3) {
        HideObject(params->routeScreens[0]);
        MOBY_DestroyMoby__FP4MobybN21(params->routeBlockers[0], 1, 1, 1);
        Spawner_Spawn__FUi(state->firstSpawners[0]);
        Spawner_Spawn__FUi(state->firstSpawners[1]);
        Spawner_Spawn__FUi(state->firstSpawners[2]);
        AddTarget(params->targetList, params->routeTargets[0]);
    } else {
        HideObject(params->routeScreens[1]);
        MOBY_DestroyMoby__FP4MobybN21(params->routeBlockers[1], 1, 1, 1);
        Spawner_Spawn__FUi(state->secondSpawners[0]);
        Spawner_Spawn__FUi(state->secondSpawners[1]);
        Spawner_Spawn__FUi(state->secondSpawners[2]);
        Spawner_Spawn__FUi(state->secondSpawners[3]);
        AddTarget(params->targetList, params->routeTargets[1]);
    }
}

void Level06LabController_FirstUpdate__FP4Moby(Moby *self)
{
    LabControllerParams *params = self->params;
    LabControllerState *state = self->state;
    MATRIX4 matrix;
    unsigned char index;

    LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, 0, &index);
    if (index == 0) {
        state->route = 0;
        if (state->showHelp)
            ((HelpTextParams *)params->helpText->params)->enabled = 1;
        if (GADGET_PlayerHasGadget__FUi(15)) {
            RemoveEntryMobys(params);
            ContinuePoint_Enable__FP4Moby(params->gadgetPoint);
            ContinuePoint_Disable__FP4Moby(params->startPoint);
        } else {
            ContinuePoint_Enable__FP4Moby(params->startPoint);
            ContinuePoint_Disable__FP4Moby(params->gadgetPoint);
        }
    } else if (index == 1) {
        RemoveBoltThieves(params);
        OpenRoute(params, state);
        RemoveEntryMobys(params);
    } else if (index == 2) {
        RemoveBoltThieves(params);
        OpenRoute(params, state);
        RemoveEntryMobys(params);
    }
}
