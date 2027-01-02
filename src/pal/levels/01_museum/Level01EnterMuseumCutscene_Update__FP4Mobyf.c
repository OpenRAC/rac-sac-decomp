/* Level01EnterMuseumCutscene_Update__FP4Mobyf -- 952 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the scene in which Clank enters the museum: waits for him at the trigger,
 * frames the entrance with the camera, clears the characters outside, and gives
 * the camera back once the player moves again.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Trigger Trigger;
typedef struct PLAYER PLAYER;
typedef struct ApeGeomInstance ApeGeomInstance;

struct Moby;

typedef struct CutsceneParams {
    Trigger *trigger;                       /* 0x00 */
    struct Moby *mobys[1];                  /* 0x04, as many as the phase says */
} CutsceneParams;

typedef struct CutsceneState {
    struct Moby *target;                    /* 0x00 */
} CutsceneState;

/* Parameters of the first linked object. */
typedef struct LinkedParams {
    char pad_00[0x10];
    struct Moby *target;                    /* 0x10 */
} LinkedParams;

typedef struct Moby {
    float matrix[16];                       /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int mobyCount;                 /* 0x3C */
} MobyType;

typedef struct ControllerState {
    int buttons;                            /* 0x00 */
    char pad_04[0xC];
    float stickX;                           /* 0x10 */
    float stickY;                           /* 0x14 */
} ControllerState;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L01_002AC600;

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern ControllerState *CONTROLLER_GetState__FUi(unsigned int context);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap, float time, ApeGeomInstance *instance);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int priority, float time, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int priority, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float time, int blend);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void PLAYER_SetUserCam__Fb(int on);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern unsigned char CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern void LEVEL_DontRespawnMobyImmediate__FP4Moby(Moby *moby);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float damage, int type, int strength, const VEC3 *position, const VEC3 *direction, Moby *source);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern MobyType *MOBY_GetType__FUi(unsigned int id);

#define IS_ACTIVE(moby) (((moby)->flags & 7) == 1)

/* The view of the entrance while Clank walks in. */
static __inline__ void FrameEntrance(void)
{
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&D_L01_002AC600, 1, 0.0f, 0);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(8.0f, 100, 1.0f, 3);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(3.0f, 100, 1.0f, 3);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.0f, 100, 1.0f, 3);
    CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(0.0f, 100, 1.0f, 3);
    CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(0.0f, 100, 1.0f, 3);
}

static __inline__ Moby *GetMoby(const MobyType *type, unsigned int index)
{
    return &type->mobys[index];
}

void Level01EnterMuseumCutscene_Update__FP4Mobyf(Moby *self, float dt)
{
    CutsceneParams *params = self->params;
    CutsceneState *state;
    ControllerState *pad;
    MobyType *type;
    int i;
    unsigned int j;

    switch (self->mode) {
    case 0:
        state = self->state;
        if (IS_ACTIVE(params->mobys[0])) {
            state->target = ((LinkedParams *)params->mobys[0]->params)->target;
        }
        if (state->target != 0 && !IS_ACTIVE(state->target)) {
            state->target = 0;
        }
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->mode = 1;
            CONTROLLER_SetActiveContext__FUi(0x1000);
            FrameEntrance();
            PLAYER_SetUserCam__Fb(1);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, self->matrix);
            CAMDRIVER_SetCollision__FbN20(0, 1, 1);
            for (i = 0; i < self->phase; i++) {
                if (IS_ACTIVE(params->mobys[i])) {
                    LEVEL_DontRespawnMobyImmediate__FP4Moby(params->mobys[i]);
                    MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(params->mobys[i], 1.0f, 2, 0, 0, 0, 0);
                }
            }
            if (state->target != 0) {
                MOBY_DestroyMoby__FP4MobybN21(state->target, 1, 1, 1);
            }
            type = MOBY_GetType__FUi(0x23823240);
            for (j = 0; j < type->mobyCount; j++) {
                if (IS_ACTIVE(GetMoby(type, j))) {
                    MOBY_DestroyMoby__FP4MobybN21(GetMoby(type, j), 1, 1, 1);
                }
            }
        }
        break;
    case 1:
        PLAYER_SetUserCam__Fb(1);
        CAMDRIVER_SetCollision__FbN20(0, 1, 1);
        if (CLANK_IsOnGround__FP6PLAYER(g_pActivePlayer)) {
            self->mode = 2;
            CONTROLLER_SetActiveContext__FUi(2);
        }
        break;
    case 2:
        CAMDRIVER_SetCollision__FbN20(0, 1, 1);
        pad = CONTROLLER_GetState__FUi(2);
        if (pad != 0 && (pad->buttons != 0 || pad->stickX != 0.0f || pad->stickY != 0.0f)) {
            CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(GAMETARGET_GetTargetPos__Fv(), 0, 1.0f / 125.0f, 0);
            self->timer = 125.0f;
            self->mode = 3;
        } else {
            PLAYER_SetUserCam__Fb(1);
        }
        break;
    case 3:
        CAMDRIVER_SetCollision__FbN20(0, 1, 1);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
