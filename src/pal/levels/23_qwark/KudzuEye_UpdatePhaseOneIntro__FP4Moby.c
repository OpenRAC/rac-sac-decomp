/* KudzuEye_UpdatePhaseOneIntro__FP4Moby -- 688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the intro of the kudzu eye's first phase: freezes the player, blends the
 * camera to a view from the eye, plays the roar and then hands control back.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct BlendToCameraContext {
    char pad_00[0x15C];
} BlendToCameraContext;

typedef struct KudzuEyeState {
    char pad_00[8];
    MATRIX4 camera;                 /* 0x08 */
    BlendToCameraContext blend;     /* 0x48 */
    unsigned int flags;             /* 0x1A4 */
    unsigned char introDone;        /* 0x1A8 */
} KudzuEyeState;

typedef struct StateMachine {
    char pad_00[0xDC];
} StateMachine;

typedef struct State {
    int field_00;
} State;

typedef struct PLAYER {
    char pad_00[0xAB8];
    StateMachine machine;           /* 0xAB8 */
    State scriptedState;            /* 0xB94 */
} PLAYER;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef void (*CameraUpdateFn)(float *, float *, int, void *);

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_LeftVector;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern SoundHandle D_L23_003405B8;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void PLAYER_EnableUpdate__Fb(int enable);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SoundHandle *sound, const VEC3 *pos, float volume, float pitch, int flag, float a,
    float b, float c);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *, float *, int, void *);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *, float *, int,
                                                                       void *);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int id, CameraUpdateFn update, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int id, CameraUpdateFn update, void *arg, const MATRIX4 *from, float rate,
    BlendToCameraContext *context);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void NegateVector(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void RaiseMatrix(MATRIX4 *matrix, float height)
{
    matrix->row[3].y += height;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

void KudzuEye_UpdatePhaseOneIntro__FP4Moby(Moby *self)
{
    KudzuEyeState *state = self->state;

    state->flags |= 1;
    if (state->introDone)
        return;

    if (self->phase == 0) {
        SetActiveState__12StateMachineP5State(&g_pActivePlayer->machine,
                                              &g_pActivePlayer->scriptedState);
        self->flags &= ~0x800;
        PLAYER_EnableUpdate__Fb(0);
        CopyVector((VEC3 *)&state->camera.row[3], (const VEC3 *)&self->matrix.row[3]);
        NegateVector((VEC3 *)&state->camera.row[2], &G_UpVector);
        NegateVector((VEC3 *)&state->camera.row[0], &G_AtVector);
        CopyVector((VEC3 *)&state->camera.row[1], &G_LeftVector);
        RaiseMatrix(&state->camera, 15.0f);
        self->phase = 2;
        self->timer = 0.0f;
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &state->camera,
            GetCameraMatrix(), -(1.0f / 25.0f) / 1.5f, &state->blend);
        self->timer = 0.0f;
        self->phase = 1;
    } else if (self->phase == 1) {
        state->flags &= ~1;
        PLAYER_EnableUpdate__Fb(0);
        self->timer += 1.0f / 25.0f;
        if (MOBY_GetMobyAnim__FPC4Moby(self) != 2 && self->timer >= 2.0f) {
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L23_003405B8, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
        }
        if (self->timer >= 3.25f) {
            SetActiveState__12StateMachineP5State(&g_pActivePlayer->machine, 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            self->mode = 2;
        }
    }
}
