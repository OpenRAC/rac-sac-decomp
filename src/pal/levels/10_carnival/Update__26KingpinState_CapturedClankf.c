/* Update__26KingpinState_CapturedClankf -- 376 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the state in which the kingpin has caught the player: fails the mission with the
 * reason of the room, and turns the camera and the kingpin to the player.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct KingpinVars {
    char pad0[0x20];
    int anim;
    char pad24[0x50];
    float turnSpeed[8];
    float turnAngle[4];
} KingpinVars;

typedef struct Moby {
    char pad0[0x30];
    VEC3 position;
    char pad3C[0x1C];
    KingpinVars *vars;
} Moby;

typedef struct StateContext {
    char pad0[0x10];
    Moby *moby;
} StateContext;

typedef struct KingpinState {
    void *vtable;
    StateContext *context;
    int pad8;
    unsigned char room;
} KingpinState;

typedef struct CLANK {
    char pad0[0x3BC];
    int state;
} CLANK;

typedef struct SpringParams { float words[4]; } SpringParams;
extern CLANK *g_pActivePlayer;
extern SpringParams D_L10_002AEA88;
extern void CLANK_MissionFailed__FP5CLANKP4Mobyi(CLANK *clank, Moby *moby, int text);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float speed, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float speed, int blend);
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int blend);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int player, VEC3 *position);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);

void Update__26KingpinState_CapturedClankf(KingpinState *self, float dt)
{
    CLANK *clank = g_pActivePlayer;
    Moby *moby = self->context->moby;
    KingpinVars *vars = moby->vars;
    VEC3 *position;
    VEC3 target;

    if (clank->state != 0xA1) {
        int text = -1;

        switch (self->room) {
        case 0:
            text = 0x7A1;
            break;
        case 1:
            text = 0x7A3;
            break;
        case 2:
            text = 0x7A2;
            break;
        case 3:
            text = 0x7A4;
            break;
        case 5:
            text = 0x7A6;
            break;
        case 4:
            text = 0x7A8;
            break;
        }
        CLANK_MissionFailed__FP5CLANKP4Mobyi(clank, moby, text);
    }
    position = &moby->position;
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(5.0f, 100, 1.0f, 2);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(2.0f, 100, 1.0f, 2);
    CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(position, 1.0f, -CAMERA_GetFov__Fv(), 0);
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        vars->anim = 9;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.1f, 0, 1, 0.0f);
    }
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, vars->turnSpeed, vars->turnAngle, &target, &D_L10_002AEA88);
}
