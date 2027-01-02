/* Lvl01Intro_Update__FP4Mobyf -- 1812 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the level's intro: walks the player in, blends to the intro camera and
 * flies it along its curves while the guards march off, then gives control
 * back. The ambient music volume follows the camera's position.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    float m[4][4];              /* 0x00 */
} MATRIX4;

typedef struct Curve {
    int unk_00;                 /* 0x00 */
    VEC3 *points;               /* 0x04 */
} Curve;

typedef struct BlendToCameraContext {
    char pad_00[0x78];
} BlendToCameraContext;

typedef struct IntroState {
    BlendToCameraContext blend; /* 0x00 */
    float speed;                /* 0x78 */
    char pad_7C[8];
    float ambientScale;         /* 0x84 */
    char pad_88[1];
    unsigned char ambientMode;  /* 0x89 */
} IntroState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    struct IntroParams *params; /* 0x54 */
    IntroState *state;          /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

typedef struct IntroParams {
    Curve *curves[4];           /* 0x00 */
    Moby *leader;               /* 0x10 */
    Moby *guards[3];            /* 0x14 */
    Moby *hidden;               /* 0x20 */
} IntroParams;

typedef struct State {
    char pad_00[0x4C];
} State;

typedef struct StateMachine {
    char pad_00[0x204];
} StateMachine;

typedef struct PLAYER {
    char pad_00[0x20];
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x220];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x850];
    StateMachine machine;       /* 0xAB4 */
    State scriptedState;        /* 0xCB8 */
} PLAYER;

typedef float *(*CameraUpdateFn)(float *out, float *in, int camera, void *data);

extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern struct { int *value; } D_L02_002120BC;
extern struct { void *instance; } D_L02_002120B8;

extern void *memset(void *dst, int value, u32 size);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_Reset__Fv(void);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern void *SNDSTREAM_Play__FPCcPif11STREAM_TYPE(const char *name, int *volume, float scale, int type);
extern void SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(void *instance, float time, float volume);
extern void SNDSTREAM_StopInstance__FP19SoundStreamInstance(void *instance);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int camera, void *data);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int camera, CameraUpdateFn update, void *data, const MATRIX4 *from, float speed, BlendToCameraContext *context);
extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern int Lvl01Intro_FollowCurve__FP4MobyP5Curveff(Moby *self, Curve *curve, float speed, float turn);
extern void Lvl01Intro_ResetFollowCurve__FP4Moby(Moby *self);
extern void Lvl01GuardProp_WalkForward__FP4Mobyff(Moby *guard, float distance, float speed);
extern void LevelMusic_SetAmbientScale__Ff(float scale);

#define NUM_GUARDS 3.0f

static __inline__ void VEC3_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void Lvl01Intro_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    IntroParams *params = self->params;
    IntroState *state = self->state;
    unsigned int i;

    CAMDRIVER_EnableControl__Fb(0);

    switch (self->mode) {
    case 0:
        SetActiveState__12StateMachineP5State(&player->machine, &player->scriptedState);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
        self->timer = 2.0f;
        D_L02_002120B8.instance = SNDSTREAM_Play__FPCcPif11STREAM_TYPE("02a", D_L02_002120BC.value, 1.0f, 0);
        params->hidden->flags |= 0x20;
        self->mode = 1;
        break;
    case 1:
        if (self->phase == 0) {
            VEC4 pos;
            const MATRIX4 *from;
            float step = self->timer >= (5.0f * (1.0f / 25.0f)) ? (5.0f * (1.0f / 25.0f)) : self->timer;

            memset(&pos, 0, sizeof(pos));
            pos.w = 1.0f;
            pos.x = player->pos.x + player->forward.x * step;
            pos.z = player->pos.z + player->forward.z * step;
            PLAYER_SetPosition__FPC4VEC3((VEC3 *)&pos);
            self->timer -= step;
            if (self->timer <= 0.0f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.125f, 0, 1, 0.0f);
                VEC3_Copy(&self->pos, &params->curves[0]->points[0]);
                from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
                CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self, from, -(1.0f / 25.0f) / 1.5f, &state->blend);
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.0f) {
                state->speed = 8.0f * (1.0f / 25.0f);
                self->mode = 2;
                self->phase = 0;
                self->timer = 0.0f;
            }
        }
        break;
    case 2:
        CAMERA_SetNearFarDepth__Fff(0.5f, CAMERA_GetFarDepth__Fv());
        if (Lvl01Intro_FollowCurve__FP4MobyP5Curveff(self, params->curves[0], 8.0f * (1.0f / 25.0f), 0.06f)) {
            Lvl01Intro_ResetFollowCurve__FP4Moby(self);
            Lvl01GuardProp_WalkForward__FP4Mobyff(params->leader, 30.0f, 0.75f * (1.0f / 25.0f));
            self->mode = 3;
        }
        break;
    case 3:
        CAMERA_SetNearFarDepth__Fff(0.5f, CAMERA_GetFarDepth__Fv());
        if (Lvl01Intro_FollowCurve__FP4MobyP5Curveff(self, params->curves[1], 8.0f * (1.0f / 25.0f), 0.06f)) {
            for (i = 0; i < NUM_GUARDS; i++) {
                Lvl01GuardProp_WalkForward__FP4Mobyff(params->guards[i], 30.0f, 0.75f * (1.0f / 25.0f));
            }
            params->hidden->flags &= ~0x20;
            MOBY_DestroyMoby__FP4MobybN21(params->leader, 1, 1, 1);
            Lvl01Intro_ResetFollowCurve__FP4Moby(self);
            self->mode = 4;
        }
        break;
    case 4:
        if (Lvl01Intro_FollowCurve__FP4MobyP5Curveff(self, params->curves[2], 8.0f * (1.0f / 25.0f), 0.02f)) {
            for (i = 0; i < NUM_GUARDS; i++) {
                MOBY_DestroyMoby__FP4MobybN21(params->guards[i], 1, 1, 1);
            }
            Lvl01Intro_ResetFollowCurve__FP4Moby(self);
            self->mode = 5;
            self->phase = 0;
        }
        break;
    case 5:
        CAMERA_SetNearFarDepth__Fff(0.5f, CAMERA_GetFarDepth__Fv());
        if (self->phase == 0) {
            Lvl01Intro_FollowCurve__FP4MobyP5Curveff(self, params->curves[3], 8.0f * (1.0f / 25.0f), 0.06f);
            if (self->pos.x < -45.0f) {
                SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(D_L02_002120B8.instance, 2.5f, 0.0f);
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 2.5f) {
                SNDSTREAM_StopInstance__FP19SoundStreamInstance(D_L02_002120B8.instance);
                SetActiveState__12StateMachineP5State(&g_pActivePlayer->machine, 0);
                CAMDRIVER_Reset__Fv();
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    case 6:
        MOBY_DestroyMoby__FP4MobybN21(params->leader, 1, 1, 1);
        for (i = 0; i < NUM_GUARDS; i++) {
            MOBY_DestroyMoby__FP4MobybN21(params->guards[i], 1, 1, 1);
        }
        LevelMusic_SetAmbientScale__Ff(1.0f);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }

    if (state->ambientMode == 0) {
        if (self->pos.z <= 21.0f) {
            state->ambientMode = 1;
        }
    } else if (state->ambientMode == 1) {
        state->ambientScale -= 1.0f / (1.25f * 25.0f);
        if (state->ambientScale < 0.0f) {
            state->ambientScale = 0.0f;
        }
        if (self->pos.x <= -14.0f) {
            state->ambientMode = 2;
        }
    } else if (state->ambientMode == 2) {
        state->ambientScale += 1.0f / (1.25f * 25.0f);
        if (state->ambientScale > 1.0f) {
            state->ambientScale = 1.0f;
        }
    }
    LevelMusic_SetAmbientScale__Ff(state->ambientScale);
}
