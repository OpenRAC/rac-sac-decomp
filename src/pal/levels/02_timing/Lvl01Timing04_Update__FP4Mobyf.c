/* Lvl01Timing04_Update__FP4Mobyf -- 2620 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the button-timing fight against the guards of one section: starts the input
 * sequence with a camera behind the player, turns the guards away while the player
 * poses, then blends to the winning camera, plays the attack and ends the event.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { VEC3 v; float w; } VEC4;

typedef struct MATRIX3 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 fwd;                               /* 0x20 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 fwd;                               /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

struct State;
struct BlendToCameraContext;

typedef struct StateMachine { int current; } StateMachine;

typedef struct SectionInput {
    const void *buttons;                    /* 0x00 */
    int count;                              /* 0x04 */
} SectionInput;

typedef struct TimedButtonControllerSectionInfo {
    int field_00;                           /* 0x00 */
    const int *anims;                       /* 0x04 */
    char pad_08[0x10];
    float damage;                           /* 0x18 */
} TimedButtonControllerSectionInfo;

typedef struct Timing04Params {
    struct Moby *guards[3];                 /* 0x00 */
    struct Moby *timingController;          /* 0x0C */
    struct Moby *buttonController;          /* 0x10 */
    struct Moby *blocker;                   /* 0x14 */
    int section;                            /* 0x18 */
} Timing04Params;

typedef struct Timing04State {
    struct Moby *guard;                     /* 0x00 */
    MATRIX4 camera;                         /* 0x04 */
    char blend[0x6C];                       /* 0x44 */
    unsigned char guardIndex;               /* 0xB0 */
} Timing04State;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    Timing04Params *params;                 /* 0x54 */
    Timing04State *state;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10];
    float health;                           /* 0x274 */
    float maxHealth;                        /* 0x278 */
    char pad_27C[0x838];
    StateMachine machine;                   /* 0xAB4 */
    char pad_AB8[0x200];
    int defaultState;                       /* 0xCB8 */
} PLAYER;

typedef struct ActivePlayer { PLAYER *player; } ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern VEC3 G_UpVector;
extern const float D_L02_00249AD0[];
extern const TimedButtonControllerSectionInfo D_L02_00249AD8[];
extern const int D_L02_00249B10[];
extern const SectionInput g_l1ts_input_sequences[];

extern float sqrtf(float x);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int id, void *fn, void *arg, const MATRIX4 *from, float rate, struct BlendToCameraContext *context);
extern void LEVEL_OverrideGroup__FUcb(unsigned char group, int flag);
extern int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *self, Moby *controller, const TimedButtonControllerSectionInfo *info, const SectionInput *input, unsigned char sequence);
extern int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int flag, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void Lvl01GuardProp_LookTheOtherWay__FP4Moby(Moby *guard);
extern void Lvl01GuardProp_Attack__FP4Mobyf(Moby *guard, float damage);
extern void Lvl01GuardProp_GetOwned__FP4Moby(Moby *guard);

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

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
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
static __inline__ void BuildBasis(MATRIX4 *m, VEC3 *up)
{
    m->fwd.w = 0.0f;
    Cross(&m->left.v, up, &m->fwd.v);
    m->left.w = 0.0f;
    Normalize(&m->left.v);
    Cross(&m->up.v, &m->fwd.v, &m->left.v);
    m->up.w = 0.0f;
}

static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, VEC3 *up)
{
    Sub(&m->fwd.v, target, &m->pos.v);
    Normalize(&m->fwd.v);
    BuildBasis(m, up);
}

void Lvl01Timing04_Update__FP4Mobyf(Moby *self, float dt)
{
    Timing04Params *params = self->params;
    Timing04State *state = self->state;
    Moby *controller = params->buttonController;
    MATRIX3 rotation;
    VEC4 target;
    MATRIX4 matrix;

    if (self->mode == 0) {
        self->mode = 1;
    } else if (self->mode == 1) {
        int section;
        int sequence;

        if (params->blocker != 0 && (params->blocker->flags & 1)) {
            return;
        }
        section = params->section;
        sequence = D_L02_00249B10[section];
        if (Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                params->timingController, controller, &D_L02_00249AD8[section],
                &g_l1ts_input_sequences[sequence], sequence)) {
            VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, -1.1f);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
            AddScaled(&self->matrix.pos.v, &self->matrix.fwd.v, -3.0f);
            target.v.y = 2.0f;
            target.w = 1.0f;
            PointAlongFlat(&target.v, &self->matrix.pos.v, &self->matrix.fwd.v, 10.0f);
            LookAt(&self->matrix, &target.v, &G_UpVector);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &self->matrix);
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        LEVEL_OverrideGroup__FUcb(1, 0);
        if (TimedButtonController_InputSequenceFinished__FP4Moby(controller)) {
            self->mode = 3;
        }
    } else if (self->mode == 3) {
        Moby *playerMoby;

        LEVEL_OverrideGroup__FUcb(1, 0);
        playerMoby = g_pActivePlayer.player->moby;
        if (self->phase == 0) {
            if (MOBY_GetMobyAnim__FPC4Moby(playerMoby) == D_L02_00249AD8[0].anims[0]
                && MOBY_GetMobyAnimTime__FPC4Moby(playerMoby) >= 1.0f / 6.0f) {
                Lvl01GuardProp_LookTheOtherWay__FP4Moby(params->guards[state->guardIndex]);
                state->guardIndex++;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (MOBY_GetMobyAnim__FPC4Moby(playerMoby) != D_L02_00249AD8[0].anims[0]) {
                self->phase = 0;
            }
        }
        if (IsInMode(controller, 5)) {
            if (TimedButtonController_DidPlayerSucceed__FP4Moby(controller) == 1) {
                CopyMatrix(&matrix, &g_pActivePlayer.player->matrix);
                ResetW(&matrix);
                matrix.pos.v.z = D_L02_00249AD0[params->section];
                Negate(&matrix.fwd.v);
                Negate(&matrix.left.v);
                state->guard = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9869E24A, 0x0E154F91, &matrix, 0);
                Copy(&state->camera.pos.v, &self->matrix.pos.v);
                LookAt(&state->camera, &g_pActivePlayer.player->matrix.pos.v, &G_UpVector);
                ResetW(&state->camera);
                CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
                    CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &state->camera, &self->matrix,
                    -1.0f / 25.0f, (struct BlendToCameraContext *)state->blend);
            }
            self->mode = 4;
        }
    } else if (self->mode == 4) {
        LEVEL_OverrideGroup__FUcb(1, 0);
        if (IsInMode(controller, 6)) {
            if (TimedButtonController_DidPlayerSucceed__FP4Moby(controller) == 1) {
                SetActiveState__12StateMachineP5State(&g_pActivePlayer.player->machine, (struct State *)&g_pActivePlayer.player->defaultState);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_pActivePlayer.player->moby, 0x3C, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
                self->mode = 5;
                Lvl01GuardProp_Attack__FP4Mobyf(state->guard, g_pActivePlayer.player->maxHealth * D_L02_00249AD8[params->section].damage);
            } else {
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    } else if (self->mode == 5) {
        PLAYER *player;

        LEVEL_OverrideGroup__FUcb(1, 0);
        player = g_pActivePlayer.player;
        if (self->phase == 1) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.4f) {
                if (!IsDead(g_pActivePlayer.player)) {
                    Lvl01GuardProp_GetOwned__FP4Moby(state->guard);
                    self->phase = 2;
                }
            }
        } else if (self->phase == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
                SetActiveState__12StateMachineP5State(&player->machine, 0);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    }
}
