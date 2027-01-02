/* DamController_Update__FP4Mobyf -- 512 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the dam level: gathers the leaks that are open, keeps the camera and the HUD set
 * for it, plays the current scene and shows the number of the round reached.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x34C];
    int unk_34C;                    /* 0x34C */
} PLAYER;

/* A group moby: its mode is the number of members. */
typedef struct MobyGroup {
    char pad_00[0x45];
    unsigned char count;            /* 0x45 */
    char pad_46[0xE];
    Moby **members;                 /* 0x54 */
} MobyGroup;

typedef struct DamControllerParams {
    MobyGroup *leaks;               /* 0x00 */
    char pad_04[0x1C];
    Moby *rounds[20];               /* 0x20 */
} DamControllerParams;

typedef struct DamControllerState {
    char pad_00[0x74];
    unsigned int round;             /* 0x74 */
} DamControllerState;

extern PLAYER *g_pActivePlayer;
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void *memset(void *dst, int value, unsigned int size);
extern int DamLeak_IsLeaking__FP4Moby(Moby *leak);
extern void HUD_HideBoltCounter__FUi(unsigned int player);
extern void HUD_HideAmmoCounter__FUi(unsigned int player);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time,
                                                          int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time,
                                                        int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time,
                                                              int blend);
extern void DamController_CheckForCutscenes__FP4MobyUiPP4Moby(Moby *self, unsigned int count,
                                                             Moby **leaks);
extern void DamController_UpdateCrackScene__FP4Moby(Moby *self);
extern void DamController_UpdatePlugScene__FP4Moby(Moby *self);
extern void DamController_UpdateFailScene__FP4Moby(Moby *self);
extern void HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(unsigned int label, unsigned int round,
                                                  unsigned int total, unsigned char time,
                                                  const char *text);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ Moby **MemberAt(const MobyGroup *group, unsigned int index)
{
    return &group->members[index];
}

/* Lists the leaks of the group that are open; the rest of the list is empty. */
static __inline__ unsigned int GatherLeaking(const DamControllerParams *params, Moby **leaking)
{
    unsigned int count = params->leaks->count;
    unsigned int leakingCount = 0;
    unsigned int i;

    memset(leaking, 0, 16 * sizeof(Moby *));
    for (i = 0; i < count; i++) {
        Moby *leak = *MemberAt(params->leaks, i);

        if (DamLeak_IsLeaking__FP4Moby(leak))
            leaking[leakingCount++] = leak;
    }
    return leakingCount;
}

void DamController_Update__FP4Mobyf(Moby *self, float dt)
{
    DamControllerParams *params = self->params;
    DamControllerState *state = self->state;
    Moby *leaking[16];
    unsigned int leakingCount;
    unsigned int round;

    g_pActivePlayer->unk_34C = 0x13;
    SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
    leakingCount = GatherLeaking(params, leaking);

    HUD_HideBoltCounter__FUi(50);
    HUD_HideAmmoCounter__FUi(50);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(14.0f, 1000, 0.1f, 3);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(3.0f, 1000, 0.1f, 3);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(-0.5f, 1000, 0.1f, 3);
    DamController_CheckForCutscenes__FP4MobyUiPP4Moby(self, leakingCount, leaking);

    if (self->mode == 1)
        DamController_UpdateCrackScene__FP4Moby(self);
    else if (self->mode == 2)
        DamController_UpdatePlugScene__FP4Moby(self);
    else if (self->mode == 3)
        DamController_UpdateFailScene__FP4Moby(self);

    for (round = state->round; round < 20; round++) {
        if (IsInMode(params->rounds[round], 3))
            state->round = round;
    }
    HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(0x436, state->round + 1, 20, 75, 0);
}
