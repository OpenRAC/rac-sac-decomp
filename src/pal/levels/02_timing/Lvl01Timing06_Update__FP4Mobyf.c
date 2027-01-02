/* Lvl01Timing06_Update__FP4Mobyf -- 3620 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the sixth timing section: walks Clank in, follows the guard with the camera,
 * starts the button controller, pushes the plant along with the player and plays
 * the winning or losing exit.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Tie {
    MATRIX4 matrix; /* 0x00 */
} Tie;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    struct Timing06Params *params; /* 0x54 */
    struct Timing06State *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct Timing06Params {
    Moby *previousController; /* 0x00 */
    Moby *controller; /* 0x04 */
    Moby *trigger; /* 0x08 */
    Moby *guard; /* 0x0C */
    Tie *plant; /* 0x10 */
} Timing06Params;

typedef struct Timing06State {
    unsigned char leavesEmitted; /* 0x00 */
} Timing06State;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    char pad_00[0x204];
} StateMachine;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
    char pad_264[0x10];
    float health; /* 0x274 */
    float maxHealth; /* 0x278 */
    char pad_27C[0x838];
    StateMachine states; /* 0xAB4 */
    State stateIdle; /* 0xCB8 */
} PLAYER;

struct BlendToCameraContext;
struct Confetti_EmitterConfig;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern unsigned int g_frameCount;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 D_L02_003489E0;
extern struct BlendToCameraContext D_L02_00347D28;
extern const VEC3 D_L02_00249B88;
extern const VEC3 D_L02_00249B98;
extern const unsigned int D_L02_00249BB0[];
extern const struct Confetti_EmitterConfig D_L02_00249BB8;
extern const struct Confetti_EmitterConfig D_L02_00249C18;
extern const char D_L02_00249C78[];
extern float D_L02_00249C90;
extern const char D_L02_002489C0[];

extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void CAMDRIVER_Reset__Fv(void);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(const VEC3 *direction, int priority, float weight, int blend);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *fn, void *arg, const MATRIX4 *from, float speed, struct BlendToCameraContext *context);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void TIE_SetGeomMatrix__FP3Tie(Tie *tie);
extern void Lvl01GuardProp_WalkForward__FP4Mobyff(Moby *guard, float distance, float speed);
extern void Lvl01GuardProp_TurnTo__FP4MobyPC4VEC3Ui(Moby *guard, const VEC3 *direction, unsigned int frames);
extern void Lvl01GuardProp_Attack__FP4Mobyf(Moby *guard, float damage);
extern void Lvl01GuardProp_GetOwned__FP4Moby(Moby *guard);
extern int Lvl01Timing06_IntroWalkClank__FP4Moby(Moby *self);
extern void Lvl01Timing06_EmitLeaves__FP3TieUiPC22Confetti_EmitterConfigPCUi(Tie *plant, unsigned int count, const struct Confetti_EmitterConfig *config, const unsigned int *colors);
extern int Lvl01TimingController_ShouldActivate__FP4Moby(Moby *moby);
extern int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *from, Moby *to, const void *section, const void *inputs, unsigned char numInputs);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer->health <= 0.0f;
}

static __inline__ int IsControllerRunning(const Moby *controller)
{
    int running = 0;

    if (controller->flags & 1) {
        running = controller->mode >= 3;
    }
    return running;
}

static __inline__ int IsControllerFinished(const Moby *controller)
{
    return controller->mode == 6;
}

void Lvl01Timing06_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    PLAYER *player = g_pActivePlayer;
    Timing06Params *params = self->params;
    Timing06State *state = self->state;
    Moby *controller = params->controller;
    unsigned char running;

    switch (self->mode) {
    case 0:
        self->mode = 1;
        break;

    case 1:
        if ((params->trigger->flags & 1) && !Lvl01TimingController_ShouldActivate__FP4Moby(controller)) {
            break;
        }
        CAMDRIVER_Reset__Fv();
        SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, self);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
        self->mode = 2;
        self->timer = 5.0f;
        self->phase = 0;
        break;

    case 2:
        if (self->phase == 0) {
            if (Lvl01Timing06_IntroWalkClank__FP4Moby(self)) {
                const MATRIX4 *from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;

                Copy3(&D_L02_003489E0.pos, &D_L02_00249B88);
                LookAt(&D_L02_003489E0, &params->guard->matrix.pos, &G_UpVector);
                SetAffine(&D_L02_003489E0);
                CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L02_003489E0, from,
                    -1.0f / 50.0f, &D_L02_00347D28);
                CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(
                    (const VEC3 *)&self->matrix.forward, 10000, 1.0f, 3);
                CAMDRIVER_EnableControl__Fb(0);
                Lvl01GuardProp_WalkForward__FP4Mobyff(params->guard, 8.0f, 3.5f * (1.0f / 25.0f));
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 30, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
                self->timer = 3.5f;
            }
        } else if (self->phase == 1) {
            CAMDRIVER_EnableControl__Fb(0);
            LookAt(&D_L02_003489E0, &params->guard->matrix.pos, &G_UpVector);
            self->timer -= 1.0f / 25.0f;
            if (self->timer <= 0.0f) {
                Copy3(&self->matrix.pos, &D_L02_00249B98);
                LookAt(&self->matrix, &params->plant->matrix.pos, &G_UpVector);
                SetAffine(&self->matrix);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
                Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    params->previousController, controller, D_L02_00249C78, D_L02_002489C0, 7);
                self->mode = 3;
                self->phase = 0;
                self->timer = 0.0f;
            }
        }
        break;

    case 3:
        LookAt(&self->matrix, &params->plant->matrix.pos, &G_UpVector);
        running = IsControllerRunning(controller);
        if (running) {
            int result;

            if ((g_frameCount & 0xF) == 0) {
                Lvl01Timing06_EmitLeaves__FP3TieUiPC22Confetti_EmitterConfigPCUi(
                    params->plant, 1, &D_L02_00249C18, D_L02_00249BB0);
            }
            if (MOBY_GetMobyAnim__FPC4Moby(player->moby) == 68) {
                float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

                if (time >= 0.166666672f && time <= 0.566666663f) {
                    VEC4 *pos = &params->plant->matrix.pos;

                    pos->x += player->matrix.forward.x * (0.3463f * ((1.0f / 25.0f) / 0.4f));
                    pos->z += player->matrix.forward.z * (0.3463f * ((1.0f / 25.0f) / 0.4f));
                }
            }
            if (self->phase == 0) {
                self->timer += 1.0f / 25.0f;
                if (self->timer >= 10.0f) {
                    VEC3 direction;

                    Negate(&direction, &controller->matrix.forward);
                    Lvl01GuardProp_TurnTo__FP4MobyPC4VEC3Ui(params->guard, &direction, 9);
                    self->phase = 1;
                }
            }
            result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            if (result != 0) {
                if (result != 1) {
                    break;
                }
                Lvl01GuardProp_Attack__FP4Mobyf(params->guard, player->maxHealth * D_L02_00249C90);
            }
            self->phase = 0;
            self->mode = 4;
        }
        break;

    case 4:
        if (IsPlayerDead()) {
            return;
        }
        if (self->phase == 0) {
            int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            float ownedTime = !result ? 1.23333335f : 1.5333333f;
            float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

            if (time >= ownedTime) {
                self->phase = 1;
                Lvl01GuardProp_GetOwned__FP4Moby(params->guard);
            }
            if (!state->leavesEmitted) {
                float leavesTime = !result ? 0.466666669f : 1.29999995f;

                if (time >= leavesTime) {
                    Lvl01Timing06_EmitLeaves__FP3TieUiPC22Confetti_EmitterConfigPCUi(
                        params->plant, 40, &D_L02_00249BB8, D_L02_00249BB0);
                    state->leavesEmitted = 1;
                }
            }
        } else if (IsControllerFinished(controller)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
    TIE_SetGeomMatrix__FP3Tie(params->plant);
}
