/* Lvl03DanceController_Update__FP4Mobyf -- 2132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the dance stage. Once the guard has been activated it flies a camera
 * along a curve while it looks at a point that moves along a second curve, with
 * the player hidden; it then blends to the dance camera, waits a moment and
 * hands the controls over. The opening flight is shown once only. The notes of
 * the anime woosh fade together with the woosh and are removed when it ends.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    VEC4 *points;                   /* 0x04 */
    float *distances;               /* 0x08 */
    char pad_0C[8];
    unsigned short count;           /* 0x14 */
} Curve;

typedef struct SpringParams SpringParams;
typedef struct State State;
typedef struct Moby Moby;

typedef struct BlendToCameraContext {
    char pad_00[0x18];
} BlendToCameraContext;

typedef struct StateMachine {
    char pad_00[4];
} StateMachine;

typedef struct PAR_Group {
    char pad_00[0x18];
    unsigned int color;             /* 0x18 */
    char pad_1C[0x14];
} PAR_Group;

typedef struct DanceControllerState {
    Moby *active;                   /* 0x000 */
    PAR_Group notes[6];             /* 0x004 */
    BlendToCameraContext blend;     /* 0x124 */
    char pad_13C[0x60];
    VEC3 center;                    /* 0x19C */
    VEC3 target;                    /* 0x1A8 */
    float turnSpeed;                /* 0x1B4 */
    float turnAngle;                /* 0x1B8 */
    float distance;                 /* 0x1BC */
    unsigned char wooshState;       /* 0x1C0 */
    unsigned char point;            /* 0x1C1 */
    unsigned char step;             /* 0x1C2 */
    unsigned char lookPoint;        /* 0x1C3 */
} DanceControllerState;

typedef struct DanceControllerParams {
    Moby *first;                    /* 0x00 */
    Moby *unk_04;                   /* 0x04 */
    const Curve *path;              /* 0x08 */
    const Curve *lookPath;          /* 0x0C */
    Moby *camera;                   /* 0x10 */
} DanceControllerParams;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    DanceControllerParams *params;  /* 0x54 */
    DanceControllerState *state;    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
};

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x850];
    StateMachine machine;           /* 0xAB4 */
    char pad_AB8[0x200];
    char idle[4];                   /* 0xCB8 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct DanceStep {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    float time;                     /* 0x08 */
} DanceStep;

typedef void (*RestartCallback)(void);
extern ActivePlayer g_pActivePlayer;
extern unsigned char D_L07_0025BFE0;
extern const SpringParams D_L07_00299CD0;
extern const DanceStep D_L07_00299CE0[];
extern const VEC3 G_ZeroVector;
extern const VEC3 G_UpVector;
extern const MATRIX4 g_identityMatrix;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern float sqrtf(float x);
extern unsigned char Lvl03Guard_HasActivated__Fv(void);
extern void SNDSTREAM_SetMaxMusicVolume__Ff(float volume);
extern void GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv(void);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const MATRIX4 *matrix, unsigned char index, unsigned int door, int save);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *fn, void *arg, const MATRIX4 *from, float speed, BlendToCameraContext *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void LevelMusic_StopCurrent__FUi(unsigned int slot);
extern void LevelMusic_FadeOutCurrent__FUi(unsigned int slot);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *node, float speed, float smooth, int flat, VEC3 *direction, float *distance, int stopAtEnd);
extern void Lvl03DanceController_Restart__Fv(void);
extern void SCRNMAINMENU_SetRestartCB__FPFv_v(RestartCallback callback);
extern int AnimeWoosh_GetCurrentAlpha__Fv(void);
extern int AnimeWoosh_IsActive__Fv(void);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (lengthSquared < 9.53674316e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(lengthSquared);
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

/* Rebuilds the axes of a matrix from its forward row and an up vector. */
static __inline__ void Orient(MATRIX4 *m, const VEC3 *up)
{
    Normalize((VEC3 *)&m->forward);
    m->forward.w = 0.0f;
    Cross((VEC3 *)&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize((VEC3 *)&m->right);
    Cross((VEC3 *)&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ int IsActive(const Moby *moby)
{
    if (moby->flags & 1) {
        return 1;
    }
    return 0;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

static __inline__ void ColorNotes(DanceControllerState *state)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        state->notes[i].color = AnimeWoosh_GetCurrentAlpha__Fv() << 24;
    }
}

void Lvl03DanceController_Update__FP4Mobyf(Moby *self, float dt)
{
    DanceControllerState *state = self->state;
    DanceControllerParams *params = self->params;

    Copy(&state->center, &g_pActivePlayer.player->pos);
    state->center.y += 1.0f;
    if (self->mode == 0) {
        if (Lvl03Guard_HasActivated__Fv()) {
            SNDSTREAM_SetMaxMusicVolume__Ff(1.0f);
            GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv();
            PLAYER_SetPosition__FPC4VEC3(&G_ZeroVector);
            LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(&g_identityMatrix, 0, g_pActivePlayer.player->moby->door, 0);
            if (!D_L07_0025BFE0) {
                const Curve *path;

                SetActiveState__12StateMachineP5State(&g_pActivePlayer.player->machine, (State *)&g_pActivePlayer.player->idle);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
                CONTROLLER_SetActiveContext__FUi(0);
                path = params->path;
                Copy((VEC3 *)&self->matrix.pos, (const VEC3 *)&path->points[0]);
                Subtract((VEC3 *)&self->matrix.forward, (const VEC3 *)&path->points[1], (const VEC3 *)&self->matrix.pos);
                Orient(&self->matrix, &G_UpVector);
                Copy(&state->target, (const VEC3 *)&path->points[1]);
                g_pActivePlayer.player->moby->flags |= 0x20;
                state->point = 0;
                state->step = 0;
                state->lookPoint = 0;
                state->distance = 0.0f;
                self->timer = 0.0f;
                state->turnSpeed = state->turnAngle = 0.0f;
                self->mode = 2;
            } else {
                LevelMusic_StopCurrent__FUi(0);
                self->mode = 1;
            }
        }
    } else if (self->mode == 2) {
        VEC3 target;
        const Curve *curve;
        float step;

        self->timer += 1.0f / 25.0f;
        if (D_L07_00299CE0[state->step + 1].time <= self->timer) {
            state->step++;
        }
        curve = params->lookPath;
        step = 0.25f;
        for (;;) {
            float left;

            if (state->lookPoint == curve->count - 1) {
                Copy(&target, (const VEC3 *)&curve->points[curve->count - 1]);
                break;
            }
            left = curve->distances[state->lookPoint] - state->distance;
            if (left < step) {
                state->distance = 0.0f;
                step -= left;
                state->lookPoint++;
            } else {
                VEC3 side;

                state->distance += step;
                Subtract(&side, (const VEC3 *)&curve->points[state->lookPoint + 1], (const VEC3 *)&curve->points[state->lookPoint]);
                AddScaled(&target, (const VEC3 *)&curve->points[state->lookPoint], &side, state->distance / curve->distances[state->lookPoint]);
                break;
            }
            if (!(state->distance <= step)) {
                break;
            }
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&self->matrix, &state->turnSpeed, &state->turnAngle, &target, &D_L07_00299CD0);
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&self->matrix.pos, &state->target, params->path, &state->point, 0.0450000018f, 1.20000005f, 1, 0, 0, 1)) {
            g_pActivePlayer.player->moby->flags &= ~0x20;
            SetActiveState__12StateMachineP5State(&g_pActivePlayer.player->machine, 0);
            LevelMusic_FadeOutCurrent__FUi(0);
            D_L07_0025BFE0 = 1;
            self->timer = 0.0f;
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera, GetCameraMatrix(), -(1.0f / (1.5f * 25.0f)), &state->blend);
            self->mode = 3;
        }
    } else if (self->mode == 3) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.5f) {
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        CONTROLLER_SetActiveContext__FUi(0x80);
        OverrideListener(GetCameraMatrix());
        SCRNMAINMENU_SetRestartCB__FPFv_v(Lvl03DanceController_Restart__Fv);
        if (params->first != 0) {
            if (!IsActive(params->first)) {
                params->first = 0;
            }
        }
    }
    if (state->wooshState == 1) {
        ColorNotes(state);
    } else if (state->wooshState == 2) {
        if (!AnimeWoosh_IsActive__Fv()) {
            unsigned int i;

            for (i = 0; i < 6; i++) {
                PAR_DestroyGroup__FP9PAR_Group(&state->notes[i]);
            }
            state->wooshState = 0;
        } else {
            ColorNotes(state);
        }
    }
}
