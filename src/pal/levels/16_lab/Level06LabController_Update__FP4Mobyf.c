/* Level06LabController_Update__FP4Mobyf -- 2024 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the lab: requests its movies, blows up the amoeboid tubes the player gets
 * near, shows the arrival of the two big amoeboids with their own camera, and
 * opens or closes the parts of the lab as they are beaten.
 * The phase is tested against 3 a second time before the exit check, as in the
 * original, although the function has already returned in that phase.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby Moby;
typedef struct Trigger Trigger;
typedef struct ApeObj ApeObj;
typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct LabControllerParams {
    Trigger *exit;                  /* 0x00 */
    Moby *field_04;                 /* 0x04 */
    Moby *tubes_08[2];              /* 0x08 */
    Trigger *tubeTriggers[2];       /* 0x10 */
    Moby *tubes_18[2];              /* 0x18 */
    Moby *tubes_20[2];              /* 0x20 */
    Trigger *arrivals[2];           /* 0x28 */
    Moby *supports[2];              /* 0x30 */
    char pad_38[0x24];
    Trigger *blockers[2];           /* 0x5C */
    Moby *covers[2];                /* 0x64 */
    Moby *blockerList;              /* 0x6C */
    Trigger *movieB;                /* 0x70 */
    char pad_74[4];
    Moby *field_78;                 /* 0x78 */
    MATRIX4 *cameras[3];            /* 0x7C */
    char pad_88[0x18];
    MATRIX4 *tubeCamera;            /* 0xA0 */
} LabControllerParams;

typedef struct LabControllerState {
    unsigned int spawners[9];       /* 0x00 */
    unsigned char stage;            /* 0x24 */
    Moby *enemy;                    /* 0x28 */
    unsigned char movieB;           /* 0x2C */
    unsigned char camera;           /* 0x2D */
    float timer;                    /* 0x30 */
} LabControllerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[1];
    ApeObj *object;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    LabControllerState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct TriggerListParams {
    Trigger *triggers[8];           /* 0x00 */
} TriggerListParams;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern BlendToCameraContext D_L16_003BCA10;
extern const char D_L16_002B4D30[];
extern const char D_L16_002B4D40[];

struct AglMovie;
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int skippable, void (*finished)(void *), void *context, int a4, int a5);
extern void Level06LabController_FirstUpdate__FP4Moby(Moby *self);
extern void Level06LabController_MovieFinishedCB__FPv(void *context);
extern void Level06LabController_MovieBFinishedCB__FPv(void *context);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *update, void *arg, const MATRIX4 *from, float step, BlendToCameraContext *context);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void AmoeboidTubes_Explode__FP4Moby(Moby *tubes);
extern void Level06Support_Explode__FP4Moby(Moby *support);
extern Moby *Spawner_Spawn__FUi(unsigned int id);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ int GetMission(void)
{
    if (G_levelId)
        return (G_levelId - 1) / 3 + 1;
    return 0;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ int IsPlayerInside(const Trigger *trigger)
{
    return TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, &g_pActivePlayer->pos);
}

static __inline__ void BlendToPlayer(const MATRIX4 *from)
{
    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, from, -1.0f / (0.5f * 25.0f), &D_L16_003BCA10);
    CONTROLLER_SetActiveContext__FUi(2);
}

static __inline__ void BlendToMatrix(const MATRIX4 *from, MATRIX4 *to)
{
    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, to, from, -1.0f / (0.5f * 25.0f), &D_L16_003BCA10);
    CONTROLLER_SetActiveContext__FUi(0x1000);
}

static __inline__ void Hide(Moby *moby)
{
    if (moby->object != 0)
        SetVisible__6ApeObjbT1(moby->object, 0, 0);
}

static __inline__ void AddTrigger(Moby *list, Trigger *trigger)
{
    TriggerListParams *params = list->params;

    params->triggers[list->mode] = trigger;
    list->mode++;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ClampOutside(const Trigger *trigger, VEC3 *pos)
{
    TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(trigger, &pos->x, &pos->z);
}

static __inline__ void ShowAlterHelp(void)
{
    if (HUDHELP_WasShown__Fi(-0x162))
        HUDHELP_ForgetHelpWasShown__Fi(-0x162);
    SHOW_HELP(D_L16_002B4D40, -0x162);
}

void Level06LabController_Update__FP4Mobyf(Moby *self, float dt)
{
    LabControllerParams *params = self->params;
    LabControllerState *state = self->state;
    VEC3 pos;

    if (self->phase == 0) {
        VID_MovieRequest__FUibPFPv_vPviT1(0, 0, 0, 0, 0, 1);
        self->phase = 1;
        return;
    }
    if (self->phase == 1) {
        Level06LabController_FirstUpdate__FP4Moby(self);
        self->phase = 2;
    } else if (self->phase == 3) {
        return;
    }

    if (self->phase != 3 && IsPlayerInside(params->exit)) {
        if (!GLOBAL_GetFlagBitU16__FUiUc((GetMission() - 1) * 2, 2))
            VID_MovieRequest__FUibPFPv_vPviT1(2, 1, Level06LabController_MovieFinishedCB__FPv, 0, 0, 1);
        else
            Level06LabController_MovieFinishedCB__FPv(0);
        self->phase = 3;
        return;
    }
    if (state->movieB && IsPlayerInside(params->movieB)) {
        VID_MovieRequest__FUibPFPv_vPviT1(1, 1, Level06LabController_MovieBFinishedCB__FPv, 0, 0, 1);
        state->movieB = 0;
        return;
    }

    switch (state->camera) {
    case 4:
        state->timer -= dt;
        if (state->timer <= 0.0f) {
            BlendToPlayer(params->cameras[2]);
            state->camera = 0;
            SHOW_HELP(D_L16_002B4D30, -0x163);
        }
        break;
    case 1:
        state->timer -= dt;
        if (state->timer <= 0.0f) {
            BlendToPlayer(params->cameras[0]);
            MOBY_SetEnemyCanUpdate__Fb(1);
            state->camera = 0;
        }
        break;
    case 2:
        state->timer -= dt;
        if (state->timer <= 0.0f) {
            BlendToPlayer(params->cameras[1]);
            MOBY_SetEnemyCanUpdate__Fb(1);
            state->camera = 0;
        }
        break;
    case 3:
        state->timer -= dt;
        if (state->timer <= 1.75f && (params->tubes_08[0]->flags & 1)) {
            if (params->field_78->flags & 1) {
                ((int *)params->field_78->params)[3] = 0;
                MOBY_DestroyMoby__FP4MobybN21(params->field_78, 1, 1, 1);
            }
            AmoeboidTubes_Explode__FP4Moby(params->tubes_08[0]);
            AmoeboidTubes_Explode__FP4Moby(params->tubes_08[1]);
        }
        if (state->timer <= 0.0f) {
            BlendToPlayer(params->tubeCamera);
            state->camera = 0;
        }
        break;
    }

    if (state->camera != 3 && !(params->field_04->flags & 1) && (params->tubes_08[0]->flags & 1)) {
        state->camera = 3;
        state->timer = 3.0f;
        BlendToMatrix(GetCameraMatrix(), params->tubeCamera);
    }
    if ((params->tubes_18[0]->flags & 1) && IsPlayerInside(params->tubeTriggers[0])) {
        AmoeboidTubes_Explode__FP4Moby(params->tubes_18[0]);
        AmoeboidTubes_Explode__FP4Moby(params->tubes_18[1]);
    }
    if ((params->tubes_20[0]->flags & 1) && IsPlayerInside(params->tubeTriggers[1])) {
        AmoeboidTubes_Explode__FP4Moby(params->tubes_20[0]);
        AmoeboidTubes_Explode__FP4Moby(params->tubes_20[1]);
    }

    if (state->stage == 0 && IsPlayerInside(params->arrivals[0])) {
        state->stage = 1;
        state->enemy = Spawner_Spawn__FUi(state->spawners[0]);
        state->camera = 1;
        state->timer = 5.0f;
        BlendToMatrix(GetCameraMatrix(), params->cameras[0]);
        MOBY_SetEnemyCanUpdate__Fb(0);
    } else if (state->stage == 0 && IsPlayerInside(params->arrivals[1])) {
        state->stage = 2;
        state->enemy = Spawner_Spawn__FUi(state->spawners[1]);
        state->camera = 2;
        state->timer = 5.0f;
        BlendToMatrix(GetCameraMatrix(), params->cameras[1]);
        MOBY_SetEnemyCanUpdate__Fb(0);
    } else if (state->stage == 1 && !(state->enemy->flags & 1)) {
        state->stage = 3;
        Hide(params->covers[0]);
        Level06Support_Explode__FP4Moby(params->supports[0]);
        Spawner_Spawn__FUi(state->spawners[2]);
        Spawner_Spawn__FUi(state->spawners[3]);
        Spawner_Spawn__FUi(state->spawners[4]);
        AddTrigger(params->blockerList, params->blockers[0]);
        ShowAlterHelp();
    } else if (state->stage == 2 && !(state->enemy->flags & 1)) {
        state->stage = 4;
        Hide(params->covers[1]);
        Level06Support_Explode__FP4Moby(params->supports[1]);
        Spawner_Spawn__FUi(state->spawners[5]);
        Spawner_Spawn__FUi(state->spawners[6]);
        Spawner_Spawn__FUi(state->spawners[7]);
        Spawner_Spawn__FUi(state->spawners[8]);
        AddTrigger(params->blockerList, params->blockers[1]);
        ShowAlterHelp();
    } else if (state->stage == 3 && IsPlayerInside(params->blockers[0])) {
        Copy(&pos, &g_pActivePlayer->pos);
        ClampOutside(params->blockers[0], &pos);
        PLAYER_SetPosition__FPC4VEC3(&pos);
    } else if (state->stage == 4 && IsPlayerInside(params->blockers[1])) {
        Copy(&pos, &g_pActivePlayer->pos);
        ClampOutside(params->blockers[1], &pos);
        PLAYER_SetPosition__FPC4VEC3(&pos);
    }
}
