/* Lvl01Timing07_Update__FP4Mobyf -- 5488 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the seventh timing section of the first level. It walks the player in beside a guard,
 * slides the camera along the corridor, turns the player towards the first and the second
 * half of the section, starts the button controller, and then plays the losing or the winning
 * exit before the object removes itself.
 *
 * C++ source: the work matrices and positions are locals of the block that uses them. As in the
 * retail code, the active player is read again from the game's global after most calls.
 * As in the retail code too, a new player matrix first takes the whole old position, whose x, z and w
 * are then replaced; the w of its left row is cleared twice; the turn of mode 5 tests the progress
 * against its two limits again for each component; and the target of the guard is built in a cleared
 * temporary and then copied.
 */

typedef struct VEC3 {
    union {
        struct { float x, y, z; };
        float axis[3];
    };
} VEC3;

typedef struct VEC4 { VEC3 v; float w; } VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 fwd;                               /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct State { char pad_00[0x4]; } State;
typedef struct StateMachine { char pad_00[0x204]; } StateMachine;
typedef struct SectionInput SectionInput;
typedef struct SpringParams SpringParams;

typedef struct TimedButtonControllerSectionInfo {
    char pad_00[0x18];
    float damage;                           /* 0x18 */
} TimedButtonControllerSectionInfo;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    struct Timing07Params *params;          /* 0x54 */
    struct Timing07State *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct Timing07Params {
    Moby *previousController;               /* 0x00 */
    Moby *controller;                       /* 0x04 */
    Moby *trigger;                          /* 0x08 */
    Moby *guard;                            /* 0x0C */
} Timing07Params;

typedef struct Timing07State {
    float turnSpeed;                        /* 0x00 */
    float turnAngle;                        /* 0x04 */
    float startX;                           /* 0x08 */
    float exitTime;                         /* 0x0C: how far the closing camera move is */
    float moveTime;                         /* 0x10 */
} Timing07State;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10];
    float health;                           /* 0x274 */
    float maxHealth;                        /* 0x278 */
    char pad_27C[0x838];
    StateMachine states;                    /* 0xAB4 */
    State stateIdle;                        /* 0xCB8 */
} PLAYER;

typedef void (*CameraUpdate)(void);
extern "C" PLAYER *g_pActivePlayer;
extern "C" const VEC3 G_AtVector;
extern "C" const VEC3 G_UpVector;
extern "C" const VEC3 G_RightVector;
extern "C" const SpringParams D_L02_00249CB0;
extern "C" const float D_L02_00249CC0[2];
extern "C" const float D_L02_00249CC8[3];
extern "C" const VEC3 D_L02_00249CD8;
extern "C" const TimedButtonControllerSectionInfo D_L02_00249CE8;
extern "C" const SectionInput D_L02_002489D0;
extern "C" float sqrtf(float x);
extern "C" void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern "C" void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern "C" void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern "C" void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern "C" void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate update, void *arg);
extern "C" void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *direction, const SpringParams *spring);
extern "C" int Lvl01TimingController_ShouldActivate__FP4Moby(Moby *moby);
extern "C" int Lvl01TimingController_WalkPlayerForward__FffPf(float step, float dt, float *distanceLeft);

extern "C" int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *self, Moby *controller, const TimedButtonControllerSectionInfo *info, const SectionInput *input, unsigned char sequence);

extern "C" int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern "C" int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern "C" float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern "C" void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int flag, float start);
extern "C" int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern "C" void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern "C" void Lvl01GuardProp_RunToPoint__FP4MobyfPC4VEC3(Moby *guard, float speed, const VEC3 *point);
extern "C" void Lvl01GuardProp_TurnTo__FP4MobyPC4VEC3Ui(Moby *guard, const VEC3 *direction, unsigned int frames);
extern "C" void Lvl01GuardProp_Attack__FP4Mobyf(Moby *guard, float damage);
extern "C" void Lvl01GuardProp_GetOwned__FP4Moby(Moby *guard);
typedef struct Bool { bool value; } Bool;

static __inline__ Bool IsNear(float a, float b)
{
    Bool near;

    near.value = __builtin_fabsf(a - b) <= 0.00001f;
    return near;
}

static __inline__ bool IsDead(const PLAYER *player)
{
    return player->health <= 0.0f;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *a)
{
    out->v.x = a->v.x;
    out->v.y = a->v.y;
    out->v.z = a->v.z;
    out->w = a->w;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static __inline__ void PointAlongFlat(VEC3 *out, const VEC3 *start, const VEC3 *direction, float distance)
{
    out->x = start->x + direction->x * distance;
    out->z = start->z + direction->z * distance;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(square);

        Scale(v, inv);
    }
}

/* Eased interpolation between two values as t goes from zero to one. */
static __inline__ float SmoothLerp(const float *from, const float *to, float t)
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

/* Moves the camera along the corridor; tells whether it has reached the end of the way. */
static __inline__ bool SlideCamera(VEC3 *position, float from, float to, float *progress, float step)
{
    *progress += step;
    if (*progress > 1.0f) {
        *progress = 1.0f;
    }
    do {
        position->x = SmoothLerp(&from, &to, *progress);
        if (IsNear(*progress, 1.0f).value) {
            return true;
        }
    } while (0);
    return false;
}

static __inline__ void SmoothLerp3(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = SmoothLerp(&from->x, &to->x, t);
    out->y = SmoothLerp(&from->y, &to->y, t);
    out->z = SmoothLerp(&from->z, &to->z, t);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->fwd.v.x = in->fwd.v.x;
    out->fwd.v.y = in->fwd.v.y;
    out->fwd.v.z = in->fwd.v.z;
    out->fwd.w = in->fwd.w;
    out->left.v.x = in->left.v.x;
    out->left.v.y = in->left.v.y;
    out->left.v.z = in->left.v.z;
    out->left.w = in->left.w;
    out->up.v.x = in->up.v.x;
    out->up.v.y = in->up.v.y;
    out->up.v.z = in->up.v.z;
    out->up.w = in->up.w;
    out->pos.v.x = in->pos.v.x;
    out->pos.v.y = in->pos.v.y;
    out->pos.v.z = in->pos.v.z;
    out->pos.w = in->pos.w;
}

static __inline__ void ResetW(MATRIX4 *m)
{
    m->left.w = 0.0f;
    m->up.w = 0.0f;
    m->fwd.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Builds an upright basis around the forward axis of the matrix. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->left.v, up, &m->fwd.v);
    m->left.w = 0.0f;
    Normalize(&m->left.v);
    Cross(&m->up.v, &m->fwd.v, &m->left.v);
    m->up.w = 0.0f;
}

extern "C" void Lvl01Timing07_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    Timing07Params *params = self->params;
    Timing07State *state = self->state;
    Moby *controller = params->controller;

    switch (self->mode) {
    case 0:
        self->mode = 1;
        break;

    case 1: {
        VEC4 position;

        if ((params->trigger->flags & 1) && !Lvl01TimingController_ShouldActivate__FP4Moby(controller)) {
            break;
        }
        SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, controller);
        Copy4(&position, &controller->matrix.pos);
        AddScaled(&position.v, &controller->matrix.fwd.v, -7.5f);
        PLAYER_SetPosition__FPC4VEC3(&position.v);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
            CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        Lvl01GuardProp_RunToPoint__FP4MobyfPC4VEC3(params->guard, 2.5f * (1.0f / 25.0f), &controller->matrix.pos.v);
        self->mode = 2;
        self->phase = 0;
        self->timer = 7.5f;
        break;
    }

    case 2:
        if (self->phase == 0) {
            if (Lvl01TimingController_WalkPlayerForward__FffPf(5.0f * (1.0f / 25.0f), 7.5f, &self->timer)) {
                self->phase = 1;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x20, 0.125f, 0, 1, 0.0f);
                self->timer = 2.0f;
            }
        } else if (self->phase == 1) {
            VEC4 position;
            const float full = 0.75f * (1.0f / 25.0f);
            float step = full < self->timer ? full : self->timer;

            self->timer -= step;
            position.v.y = player->matrix.pos.v.y;
            position.w = 1.0f;
            PointAlongFlat(&position.v, &player->matrix.pos.v, &player->moby->matrix.fwd.v, -step);
            PLAYER_SetPosition__FPC4VEC3(&position.v);
            if (self->timer <= 0.0f) {
                self->phase = 2;
                self->timer = 10.0f;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
            }
        } else if (self->phase == 2) {
            MATRIX4 matrix;

            CopyMatrix(&matrix, &player->matrix);
            GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&matrix, &state->turnSpeed, &state->turnAngle,
                &G_AtVector, &D_L02_00249CB0);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
            if (Lvl01TimingController_WalkPlayerForward__FffPf(5.0f * (1.0f / 25.0f), 10.0f, &self->timer)) {
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (MOBY_GetMobyAnim__FPC4Moby(params->guard) == 0) {
                Lvl01GuardProp_TurnTo__FP4MobyPC4VEC3Ui(params->guard, &G_AtVector, 9);
                self->timer = 0.0f;
                self->phase = 4;
                Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    params->previousController, controller, &D_L02_00249CE8, &D_L02_002489D0, 9);
            }
        } else if (self->phase == 4) {
            if (SlideCamera(&self->matrix.pos.v, state->startX, state->startX + 9.0f, &self->timer, 1.0f / (1.5f * 25.0f))) {
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            MATRIX4 matrix;

            Copy4(&matrix.pos, &player->matrix.pos);
            matrix.pos.v.x = D_L02_00249CC8[0];
            matrix.pos.v.z = D_L02_00249CC0[0];
            Negate(&matrix.fwd.v, &G_AtVector);
            BuildBasis(&matrix, &G_UpVector);
            ResetW(&matrix);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 3;
            self->timer = 20.0f;
            self->phase = 0;
            state->exitTime = 0.0f;
            state->moveTime = 0.0f;
        }
        break;

    case 3:
        if (self->phase == 0) {
            state->moveTime += 1.0f / 25.0f;
            if (state->moveTime >= 3.5f) {
                const VEC3 *position = &g_pActivePlayer->matrix.pos.v;
                VEC3 target = { { { position->x, position->y, -24.5f } } };

                Lvl01GuardProp_RunToPoint__FP4MobyfPC4VEC3(params->guard, 4.0f * (1.0f / 25.0f), &target);
                self->phase = 1;
            }
        }
        if (self->phase == 1) {
            if (Lvl01TimingController_WalkPlayerForward__FffPf(5.0f * (1.0f / 25.0f), 20.0f, &self->timer)) {
                MATRIX4 matrix;

                Copy4(&matrix.pos, &player->matrix.pos);
                matrix.pos.v.x = D_L02_00249CC8[1];
                matrix.pos.v.z = D_L02_00249CC0[1];
                Copy(&matrix.fwd.v, &G_AtVector);
                BuildBasis(&matrix, &G_UpVector);
                ResetW(&matrix);
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
                self->phase = 2;
                self->timer = 10.0f;
            }
        } else if (self->phase == 2) {
            if (TimedButtonController_DidPlayerSucceed__FP4Moby(controller) != 2) {
                Lvl01GuardProp_RunToPoint__FP4MobyfPC4VEC3(params->guard, 4.0f * (1.0f / 25.0f), &D_L02_00249CD8);
                self->phase = 3;
                state->moveTime = 0.0f;
            }
        } else if (self->phase == 3) {
            SlideCamera(&self->matrix.pos.v, state->startX + 9.0f, 10.0f, &state->moveTime, 1.0f / 50.0f);
            if (Lvl01TimingController_WalkPlayerForward__FffPf(5.0f * (1.0f / 25.0f), 20.0f, &self->timer)) {
                Lvl01GuardProp_TurnTo__FP4MobyPC4VEC3Ui(params->guard, &G_AtVector, 9);
                self->timer = 0.0f;
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);

            if (result != 2) {
                self->timer += 1.0f / 25.0f;
                if (!(self->timer < 1.5f)) {
                    MATRIX4 matrix;

                    Copy4(&matrix.pos, &player->matrix.pos);
                    if (result == 1) {
                        matrix.pos.v.x = D_L02_00249CC8[1];
                        matrix.pos.v.z = -19.25f;
                        Negate(&matrix.fwd.v, &G_AtVector);
                    } else {
                        matrix.pos.v.x = D_L02_00249CC8[2];
                        matrix.pos.v.z = -29.0f;
                        Copy(&matrix.fwd.v, &G_AtVector);
                    }
                    BuildBasis(&matrix, &G_UpVector);
                    ResetW(&matrix);
                    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
                    self->mode = result == 1 ? 5 : 4;
                    self->phase = 0;
                    self->timer = 3.0f;
                    state->exitTime = 0.0f;
                }
            }
        }
        break;

    case 4:
        SlideCamera(&self->matrix.pos.v, state->startX, -5.0f, &state->exitTime, 1.0f / (1.25f * 25.0f));
        if (self->phase == 0) {
            if (Lvl01TimingController_WalkPlayerForward__FffPf(5.0f * (1.0f / 25.0f), 3.0f, &self->timer)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
                self->timer = 6.0f;
            }
        } else {
            MATRIX4 matrix;

            CopyMatrix(&matrix, &player->matrix);
            GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&matrix, &state->turnSpeed, &state->turnAngle,
                &self->matrix.fwd.v, &D_L02_00249CB0);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
            if (Lvl01TimingController_WalkPlayerForward__FffPf(5.0f * (1.0f / 25.0f), 6.0f, &self->timer)) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;

    case 5: {
        VEC3 toGuard;

        state->exitTime += 1.0f / (1.25f * 25.0f);
        if (state->exitTime > 1.0f) {
            state->exitTime = 1.0f;
        }
        Sub(&toGuard, &params->guard->matrix.pos.v, &self->matrix.pos.v);
        SmoothLerp3(&self->matrix.fwd.v, &G_RightVector, &toGuard, state->exitTime);
        Normalize(&self->matrix.fwd.v);
        BuildBasis(&self->matrix, &G_UpVector);
        if (self->phase == 0) {
            if (Lvl01TimingController_WalkPlayerForward__FffPf(5.0f * (1.0f / 25.0f), 3.0f, &self->timer)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x3C, 0.125f, 0, 1, 0.0f);
                Lvl01GuardProp_Attack__FP4Mobyf(params->guard, player->maxHealth * D_L02_00249CE8.damage);
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (!IsDead(g_pActivePlayer) && MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.4f) {
                Lvl01GuardProp_GetOwned__FP4Moby(params->guard);
                self->phase = 2;
            }
        } else {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
                self->timer += 1.0f / 25.0f;
                if (self->timer >= 0.5f) {
                    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                }
            }
        }
        break;
    }
    }
}
