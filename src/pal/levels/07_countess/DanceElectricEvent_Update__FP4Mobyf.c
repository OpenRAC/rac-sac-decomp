/* DanceElectricEvent_Update__FP4Mobyf -- 1384 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the electric floor event of the Countess dance: starts the timed
 * button section, orbits the camera while it is played, then shocks the
 * Countess or the player depending on the result.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct State State;

typedef struct StateMachine {
    State *state;
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC4 up;                    /* 0x20 */
    char pad_030[0x230];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x14];
    float field_278;            /* 0x278 */
    char pad_27C[0x838];
    StateMachine states;        /* 0xAB4 */
    char pad_AB8[0x200];
    int stateAnimate;           /* 0xCB8 */
} PLAYER;

#define TILE_COUNT 12
#define CAMERA_SPIN_STEP -0.025f

typedef struct DanceElectricEventParams {
    Moby *trigger;              /* 0x00 */
    Moby *controller;           /* 0x04 */
    Moby *countessHitSpot;      /* 0x08 */
    Moby *playerHitSpot;        /* 0x0C */
    Moby *introCamera;          /* 0x10 */
    Moby *tiles[TILE_COUNT];    /* 0x14 */
    Moby *resultCamera;         /* 0x44 */
    Moby *introSpot;            /* 0x48 */
} DanceElectricEventParams;

typedef struct DanceElectricEventState {
    float cameraAngle;          /* 0x00 */
} DanceElectricEventState;

typedef struct TimedButtonControllerSectionInfo {
    int danceAnim;              /* 0x00 */
    char pad_04[0x14];
    float damage;               /* 0x18 */
} TimedButtonControllerSectionInfo;

typedef struct SectionInput SectionInput;
typedef struct MobyShockedConfig MobyShockedConfig;

extern PLAYER *g_pActivePlayer;
extern float g_l3dc_dance_offset;
extern const TimedButtonControllerSectionInfo D_L07_00298DD0;
extern const char D_L07_00297BC8[];
extern const char D_L07_00298DF0[];

extern Moby *Countess_GetInstance__Fv(void);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern void ElectricTile_ToggleState__FP4Moby(Moby *tile);
extern void Countess_EnableAnimSounds__Fb(int enable);
extern void Countess_SetMat__FP7MATRIX4i(void *matrix, int anim);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const TimedButtonControllerSectionInfo *info, const SectionInput *inputs, unsigned char count);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void DanceGuest_Clap__Fv(void);
extern float floorf(float x);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags, PLAYER *player, int strength, Moby *source, int sound);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source, int force);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ int IsInMode(const Moby *self, int mode)
{
    return self->mode == mode;
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->timer = 0.0f;
    self->mode = mode;
    self->phase = 0;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ void ToggleTiles(DanceElectricEventParams *params)
{
    unsigned int i;

    for (i = 0; i < TILE_COUNT; i++)
        ElectricTile_ToggleState__FP4Moby(params->tiles[i]);
}

void DanceElectricEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    DanceElectricEventParams *params = self->params;
    DanceElectricEventState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->trigger)) {
            ToggleTiles(params);
            Countess_EnableAnimSounds__Fb(0);
            SetMode(self, 2);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->introCamera);
            SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, &g_pActivePlayer->stateAnimate);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, params->introSpot);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_pActivePlayer->moby, 0x53, 0.125f, 0, 1, 0.0f);
            Countess_SetMat__FP7MATRIX4i(params->introSpot, 4);
        }
        break;

    case 2:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                Countess_EnableAnimSounds__Fb(1);
                SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, 0);
                Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, &D_L07_00298DD0, (const SectionInput *)D_L07_00297BC8, 8);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                Lvl03DanceController_BeginAnimeWoosh__Fv();
                Countess_SetMat__FP7MATRIX4i(controller, D_L07_00298DD0.danceAnim - 0x4F);
                self->phase = 1;
            }
        } else {
            state->cameraAngle += CAMERA_SPIN_STEP;
            state->cameraAngle = WrapAngle(state->cameraAngle);
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->cameraAngle, 10000, 1.0f, 3);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10000, 1.0f, 3);
            CAMDRIVER_EnableControl__Fb(0);
            CAMDRIVER_SetCollision__FbN20(0, 0, 0);
            if (IsInMode(controller, 5)) {
                Moby *spot = 0;
                int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);

                if (result == 0) {
                    spot = params->countessHitSpot;
                    SetMode(self, 3);
                } else if (result == 1) {
                    spot = params->playerHitSpot;
                    SetMode(self, 4);
                }
                Countess_SetMat__FP7MATRIX4i(spot, -1);
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, spot);
                AddScaled(&countess->pos, &player->up, g_l3dc_dance_offset);
                Lvl03DanceController_StopAnimeWoosh__Fv();
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->resultCamera);
            }
        }
        break;

    case 3:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.0f) {
                ToggleTiles(params);
                DanceGuest_Clap__Fv();
                MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(countess, (const MobyShockedConfig *)D_L07_00298DF0, 0.0f, 0, player, 2, 0, 1);
                self->phase = 1;
            }
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 4:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 0.8f) {
                ToggleTiles(params);
                DanceGuest_Clap__Fv();
                MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(player->moby, (const MobyShockedConfig *)D_L07_00298DF0, 0.0f, 0, player, 2, 0, 1);
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(player->field_278 * D_L07_00298DD0.damage, 0, 1, &self->pos, 0, self, 0);
                self->phase = 1;
            }
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
