/* KudzuEye_UpdatePhaseTwoIntro__FP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the intro of the second phase of the eye: takes control away from the player and
 * starts the gas, then gives control back after three seconds.
 */

typedef struct State State;
typedef struct MATRIX4 MATRIX4;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0xAB8];
    StateMachine states;                    /* 0xAB8 */
    char pad_ABC[0xD8];
    char scriptedState[4];                  /* 0xB94 */
} PLAYER;

typedef struct KudzuEyeParams {
    struct Moby *spawner;                   /* 0x00 */
    MATRIX4 *cameraMatrix;                  /* 0x04 */
    MATRIX4 *playerMatrix;                  /* 0x08 */
} KudzuEyeParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    KudzuEyeParams *params;                 /* 0x54 */
    char pad_58[0x18];
    float timer;                            /* 0x70 */
} Moby;

extern PLAYER *g_pActivePlayer;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void PLAYER_EnableUpdate__Fb(int enable);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *data);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *data);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int system,
    void (*update)(float *, float *, int, void *), void *data);
extern void PirateSpawner_StartGassing__FP4Mobyb(Moby *spawner, int on);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void KudzuEye_UpdatePhaseTwoIntro__FP4Moby(Moby *self)
{
    KudzuEyeParams *params = self->params;

    if (self->phase == 0) {
        SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, (State *)g_pActivePlayer->scriptedState);
        PLAYER_EnableUpdate__Fb(0);
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, params->playerMatrix);
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
            CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameraMatrix);
        PirateSpawner_StartGassing__FP4Mobyb(params->spawner, 1);
        self->timer = 0.0f;
        self->phase = 1;
    } else if (self->phase == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 3.0f) {
            SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            self->mode = 2;
        }
    }
}
