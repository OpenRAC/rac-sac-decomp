/* Lvl01Timing08_Update__FP4Mobyf -- 2776 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the eighth timing section. It takes control of the player, walks the player to the start,
 * swings the camera around to the section's view and hands over to the button controller. When the
 * sequence is over the camera swings back, and the player goes on or takes damage.
 *
 * C++ source: the position of the player and the direction to the target are locals of the block that
 * uses them. The retail code itself tests phase < 4 again inside the branch for phase 1, where the test
 * is redundant, and tests the progress of the turn against its two limits again for each component.
 * The helper that moves the height also tells when it has arrived, as in the seventh section; that
 * answer is not used here and leaves no instruction.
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

typedef struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    struct Timing08Params *params; /* 0x54 */
    struct Timing08State *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct Timing08Params {
    Moby *previousController; /* 0x00 */
    Moby *controller; /* 0x04 */
    Moby *trigger; /* 0x08 */
} Timing08Params;

typedef struct Timing08State {
    float moveProgress; /* 0x00 */
    float turnProgress; /* 0x04 */
    float startHeight; /* 0x08 */
    VEC3 startForward; /* 0x0C */
    char blend[0x78]; /* 0x18 */
} Timing08State;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct CameraSwing {
    float speed; /* 0x00 */
    float from; /* 0x04 */
    float to; /* 0x08 */
} CameraSwing;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    char pad_00[0x204];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos; /* 0x030 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
    char pad_264[0x10];
    float health; /* 0x274 */
    float maxHealth; /* 0x278 */
    char pad_27C[0x838];
    StateMachine states; /* 0xAB4 */
    State stateIdle; /* 0xCB8 */
} PLAYER;

typedef float *(*CameraUpdate)(float *out, float *in, int id, void *arg);

extern "C" PLAYER *g_pActivePlayer;
extern "C" CameraSwing D_L02_00249D48[];
extern "C" const VEC3 D_L02_00249D38;
extern "C" const char D_L02_00249D88[];
extern "C" const char D_L02_002489D8[];
extern "C" const float D_L02_00249DA0;
extern "C" const VEC3 G_UpVector;
extern "C" unsigned char g_cam_HasBeenUpdated;
extern "C" MATRIX4 g_cam_worldMat;
extern "C" float sqrtf(float x);
extern "C" int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float height, float *floor, int flag);
extern "C" void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern "C" int Lvl01TimingController_WalkPlayerForward__FffPf(float speed, float distance, float *walked);
extern "C" float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern "C" float *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern "C" void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate fn, void *arg);
extern "C" void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, CameraUpdate fn, void *arg, const MATRIX4 *from, float speed, void *context);
extern "C" void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern "C" void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern "C" int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int force);
extern "C" void CAMDRIVER_EnableControl__Fb(unsigned char enable);
extern "C" void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float weight, int blend);
extern "C" void CAMDRIVER_Reset__Fv(void);
extern "C" void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern "C" float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern "C" void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char a, unsigned char b, float start);
extern "C" int Lvl01TimingController_ShouldActivate__FP4Moby(Moby *moby);
extern "C" int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *from, Moby *to, const void *section, const void *inputs, unsigned char numInputs);
extern "C" void Lvl01TimingLaser_PauseLasers__Fb(unsigned char pause);
extern "C" void Lvl01TimingLaser_ResetLasers__Fv(void);
extern "C" void TimedButtonController_BlockPreSequence__FP4Mobyb(Moby *moby, int block);
extern "C" int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);
extern "C" int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);

/* Moves smoothly from one value to another as t goes from zero to one. */
static __inline__ float Smooth(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

static __inline__ unsigned char IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

/* Moves a value on from one end to the other; tells whether it has arrived. */
static __inline__ unsigned char Animate(float *value, float from, float to, float *progress, float step)
{
    *progress += step;
    if (*progress > 1.0f) {
        *progress = 1.0f;
    }
    *value = Smooth(&from, &to, *progress);
    return IsNear(*progress, 1.0f);
}

static __inline__ float EvaluateSwing(const CameraSwing *swing, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return swing->from;
    }
    if (t >= 0.999f) {
        return swing->to;
    }
    t2 = t * t;
    return (swing->to - swing->from) * (t2 * -2.0f * t + t2 * 3.0f) + swing->from;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SmoothVector(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = Smooth(&from->x, &to->x, t);
    out->y = Smooth(&from->y, &to->y, t);
    out->z = Smooth(&from->z, &to->z, t);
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

static __inline__ int IsSequenceOver(const Moby *controller)
{
    return controller->mode == 5;
}

static __inline__ int IsControllerDone(const Moby *controller)
{
    return controller->mode == 6;
}

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer->health <= 0.0f;
}

extern "C" void Lvl01Timing08_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    PLAYER *player = g_pActivePlayer;
    Timing08Params *params = self->params;
    Timing08State *state = self->state;
    Moby *controller = params->controller;
    const CameraSwing *swing;

    switch (self->mode) {
    case 0:
        self->mode = 1;
        break;

    case 1:
        if ((params->trigger->flags & 1) && !Lvl01TimingController_ShouldActivate__FP4Moby(controller)) {
            break;
        }
        SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, self);
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
            0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, GetCameraMatrix(), -1.0f / (0.5f * 25.0f), state->blend);
        CAMDRIVER_Reset__Fv();
        CAMDRIVER_EnableControl__Fb(0);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
        self->mode = 2;
        self->timer = 7.0f;
        self->phase = 0;
        break;

    case 2:
        CAMDRIVER_EnableControl__Fb(0);
        if (self->phase == 0) {
            VEC4 position;

            Copy4(&position, &player->pos);
            GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)&position, 0.5f, 0, 1);
            PLAYER_SetPosition__FPC4VEC3((VEC3 *)&position);
            if (Lvl01TimingController_WalkPlayerForward__FffPf(3.5f * (1.0f / 25.0f), 7.0f, &self->timer)) {
                const MATRIX4 *camera = GetCameraMatrix();

                CopyMatrix((MATRIX4 *)self, camera);
                state->moveProgress = 0.0f;
                state->turnProgress = 0.0f;
                state->startHeight = camera->pos.y;
                Copy3(&state->startForward, (const VEC3 *)&camera->forward);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 30, 0.125f, 0, 1, 0.0f);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            VEC3 toTarget;

            self->timer += 1.0f / 25.0f;
            state->turnProgress += 1.0f / (3.5f * 25.0f);
            if (state->turnProgress > 1.0f) {
                state->turnProgress = 1.0f;
            }
            Animate(&self->pos.y, state->startHeight, 10.0f, &state->moveProgress, 1.0f / 50.0f);
            Subtract(&toTarget, &D_L02_00249D38, (const VEC3 *)&self->pos);
            SmoothVector((VEC3 *)&self->forward, &state->startForward, &toTarget, state->turnProgress);
            Normalize(&self->forward);
            Cross(&self->right, &G_UpVector, &self->forward);
            self->right.w = 0.0f;
            Normalize(&self->right);
            Cross(&self->up, (const VEC3 *)&self->forward, &self->right);
            self->up.w = 0.0f;
            if (self->timer >= 5.0f) {
                Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    params->previousController, controller, D_L02_00249D88, D_L02_002489D8, 10);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (controller->mode == 3) {
                TimedButtonController_BlockPreSequence__FP4Mobyb(controller, 1);
                if (TimedButtonController_InputSequenceFinished__FP4Moby(controller)) {
                    self->mode = 3;
                    self->phase = 0;
                    self->timer = 0.0f;
                    Lvl01TimingLaser_PauseLasers__Fb(0);
                    Lvl01TimingLaser_ResetLasers__Fv();
                    CAMDRIVER_Reset__Fv();
                    CAMDRIVER_EnableControl__Fb(0);
                }
            }
        }
        break;

    case 3:
        swing = &D_L02_00249D48[self->phase];
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.5f) {
                TimedButtonController_BlockPreSequence__FP4Mobyb(controller, 0);
                self->phase = 1;
                self->timer = 0.0f;
            }
        } else if (self->phase == 1) {
            CAMDRIVER_EnableControl__Fb(0);
            self->timer += swing->speed;
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(EvaluateSwing(swing, self->timer), 10000, 1.0f, 3);
            if (self->timer >= 1.0f) {
                if (self->phase < 4) {
                    self->phase++;
                    self->timer = 0.0f;
                }
            }
        }
        if (IsSequenceOver(controller)) {
            if (!TimedButtonController_DidPlayerSucceed__FP4Moby(controller)) {
                self->mode = 4;
            } else {
                self->phase = 0;
                self->mode = 5;
            }
        }
        break;

    case 4:
        if (IsControllerDone(controller)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 5:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.9666667f) {
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                    player->maxHealth * D_L02_00249DA0, 0, 1, &self->pos, &self->forward, self, 0);
                self->phase = 1;
            }
        } else if (IsControllerDone(controller) && !IsPlayerDead()) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
