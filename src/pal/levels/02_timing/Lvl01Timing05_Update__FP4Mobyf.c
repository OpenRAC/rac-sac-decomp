/* Lvl01Timing05_Update__FP4Mobyf -- 3756 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the fifth timing section of the first level. It puts a guard in front of the controller
 * and keeps the camera on him, swings the camera from the guard over to the controller, starts
 * the button sequence there, and then plays the losing or the winning end before the object
 * removes itself.
 *
 * The active player is read again from the game's global when he is placed at the start, and in
 * the losing end, where the attack of the guard costs him health, because the calls in between
 * may have changed it.
 *
 * As in the retail code, the fourth component (w) of the point the camera looks at is copied and
 * never read, its height is copied and overwritten before it is read, the copied forward and left
 * axes and the place along x and z of the guard's matrix are stored before their changed values
 * are stored over them, and the turn tests its time again for the second component.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { VEC3 v; float w; } VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 fwd;                               /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct State { char pad_00[0x4]; } State;
typedef struct StateMachine { char pad_00[0x204]; } StateMachine;

typedef struct SectionInput {
    const void *buttons;                    /* 0x00 */
    int count;                              /* 0x04 */
} SectionInput;

typedef struct TimedButtonControllerSectionInfo {
    char pad_00[0x18];
    float damage;                           /* 0x18 */
} TimedButtonControllerSectionInfo;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void *postAnimCallback;                 /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x1];
    MobyAnim *anim;                         /* 0x48 */
    char pad_4C[0x8];
    struct Timing05Params *params;          /* 0x54 */
    struct Timing05State *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct Timing05Params {
    Moby *previousController;               /* 0x00 */
    Moby *controller;                       /* 0x04 */
    Moby *trigger;                          /* 0x08 */
    int section;                            /* 0x0C */
    Moby *cameraMarker;                     /* 0x10 */
} Timing05Params;

typedef struct Timing05State {
    Moby *guard;                            /* 0x00 */
    void *previousCallback;                 /* 0x04 */
    float cameraHeight;                     /* 0x08 */
} Timing05State;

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

/* The camera object that the callback of the player animation turns. */
typedef struct CameraOwner {
    Moby *moby;                             /* 0x00 */
} CameraOwner;

extern PLAYER *g_pActivePlayer;
extern VEC3 G_UpVector;
extern unsigned char g_tbcDisplayHelpMessage;
extern const char D_L02_00247E28[];
extern const TimedButtonControllerSectionInfo D_L02_00249B30[];
extern const int D_L02_00249B68[];
extern const SectionInput g_l1ts_input_sequences[];
extern CameraOwner D_L02_002120C4;
extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *pos, float *target, int id, void *context);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int Lvl01TimingController_ShouldActivate__FP4Moby(Moby *moby);

extern int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *self, Moby *controller, const TimedButtonControllerSectionInfo *info, const SectionInput *input, unsigned char sequence);

extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char form);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int flag, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Lvl01GuardProp_WalkForward__FP4Mobyff(Moby *guard, float distance, float speed);
extern void Lvl01GuardProp_Attack__FP4Mobyf(Moby *guard, float damage);
extern void Lvl01GuardProp_GetOwned__FP4Moby(Moby *guard);
extern void Lvl01Timing05_PostAnimCallback__FP4Moby(Moby *moby);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ unsigned char IsDead(const PLAYER *player)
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

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void AddScaledFlat(VEC3 *out, const VEC3 *direction, float distance)
{
    out->x += direction->x * distance;
    out->z += direction->z * distance;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SubFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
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

/* Gives a flat vector the wanted length; one that is almost zero stays as it is.
 * scale holds the squared length first and the factor afterwards. */
static __inline__ void SetLength2(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

static __inline__ void NormalizeFlat(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

/* Eased interpolation between two values. */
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

static __inline__ void SmoothLerpFlat(VEC3 *out, const VEC2 *from, const VEC2 *to, float t)
{
    out->x = SmoothLerp(&from->x, &to->x, t);
    out->z = SmoothLerp(&from->y, &to->y, t);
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

/* Builds an upright basis around the forward axis of the matrix. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->left.v, up, &m->fwd.v);
    m->left.w = 0.0f;
    Normalize(&m->left.v);
    Cross(&m->up.v, &m->fwd.v, &m->left.v);
    m->up.w = 0.0f;
}

static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Sub(&m->fwd.v, target, &m->pos.v);
    Normalize(&m->fwd.v);
    m->fwd.w = 0.0f;
    BuildBasis(m, up);
}

/* Turns the matrix towards a point, taken at the height of the matrix itself. */
static __inline__ void LookAtLevel(MATRIX4 *m, const VEC4 *point, const VEC3 *up)
{
    VEC4 target;

    Copy4(&target, point);
    target.v.y = m->pos.v.y;
    LookAt(m, &target.v, up);
}

/* Turns the camera from the guard towards the controller, as far as the timer says. */
static __inline__ void TurnToController(Moby *self, const Timing05State *state, const Moby *controller)
{
    VEC2 toController;
    VEC2 toGuard;

    SubFlat(&toController, &controller->matrix.pos.v, &self->matrix.pos.v);
    SetLength2(&toController, 1.0f);
    SubFlat(&toGuard, &state->guard->matrix.pos.v, &self->matrix.pos.v);
    SetLength2(&toGuard, 1.0f);
    SmoothLerpFlat(&self->matrix.fwd.v, &toGuard, &toController, self->timer);
    NormalizeFlat(&self->matrix.fwd.v);
    BuildBasis(&self->matrix, &G_UpVector);
}

void Lvl01Timing05_Update__FP4Mobyf(Moby *self, float dt)
{
    Timing05Params *params = self->params;
    Timing05State *state = self->state;
    Moby *controller = params->controller;

    if (self->mode == 0) {
        if (!(params->trigger->flags & 1) || Lvl01TimingController_ShouldActivate__FP4Moby(controller)) {
            PLAYER *player = g_pActivePlayer;
            MATRIX4 matrix;
            Moby *guard;

            SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, controller);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.125f, 0, 1, 0.0f);
            CopyMatrix(&matrix, &controller->matrix);
            Negate(&matrix.fwd.v);
            Negate(&matrix.left.v);
            AddScaledFlat(&matrix.pos.v, &controller->matrix.fwd.v, 11.5f);
            guard = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9869E24A, 0x0E154F91, &matrix, 0);
            *(unsigned char *)guard->params = 1;
            state->guard = guard;
            Lvl01GuardProp_WalkForward__FP4Mobyff(guard, 10.0f, 1.0f / 25.0f);
            matrix.pos.v.y = self->matrix.pos.v.y;
            LookAt(&self->matrix, &matrix.pos.v, &G_UpVector);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            self->mode = 1;
            self->phase = 0;
            self->timer = 0.0f;
            if (g_tbcDisplayHelpMessage) {
                HUDHELP_showHelp__FPCciUibT3(D_L02_00247E28, -0x7D, 0xFFFFFFFF, 1, 0);
            }
        }
    } else if (self->mode == 1) {
        PLAYER *player = g_pActivePlayer;

        if (self->phase == 0) {
            LookAtLevel(&self->matrix, &state->guard->matrix.pos, &G_UpVector);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.0f) {
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            self->timer += 1.0f / 75.0f;
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            TurnToController(self, state, controller);
            if (self->timer >= 1.0f) {
                int section;
                int sequence;

                D_L02_002120C4.moby = self;
                state->previousCallback = player->moby->anim->postAnimCallback;
                player->moby->anim->postAnimCallback = Lvl01Timing05_PostAnimCallback__FP4Moby;
                section = params->section;
                sequence = D_L02_00249B68[section];
                Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    params->previousController, controller, &D_L02_00249B30[section],
                    &g_l1ts_input_sequences[sequence], sequence);
                if (params->cameraMarker) {
                    Copy(&self->matrix.pos.v, &params->cameraMarker->matrix.pos.v);
                } else {
                    state->cameraHeight = self->matrix.pos.v.y;
                }
                self->timer = 0.0f;
                self->mode = 2;
            }
        }
    } else if (self->mode == 2) {
        if (IsInMode(controller, 5)) {
            int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            self->mode = !result ? 3 : 4;   /* zero is the winning end, in spite of the callee's name */
            CONTROLLER_SetActiveContext__FUi(0x200);
            state->cameraHeight = self->matrix.pos.v.y;
            self->phase = 0;
            self->timer = 0.0f;
        }
    } else if (self->mode == 3) {
        PLAYER *player = g_pActivePlayer;

        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 0.9f) {
                Lvl01GuardProp_Attack__FP4Mobyf(state->guard, 0.0f);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.3333334f) {
                Lvl01GuardProp_GetOwned__FP4Moby(state->guard);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    } else if (self->mode == 4) {
        PLAYER *player = g_pActivePlayer;

        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 0.93333334f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(state->guard, 13, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (!IsInMode(controller, 5)) {
                SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
                Lvl01GuardProp_Attack__FP4Mobyf(state->guard, player->maxHealth * D_L02_00249B30[params->section].damage);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x3C, 0.125f, 0, 1, 0.0f);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.4f) {
                if (!IsDead(g_pActivePlayer)) {
                    Lvl01GuardProp_GetOwned__FP4Moby(state->guard);
                    self->phase = 3;
                }
            }
        } else if (self->phase == 3) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
                SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, 0);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    }
}
