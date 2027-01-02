/* HoloMonocle_Update__FP4Mobyf -- 1680 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the monocle: zooms the first-person view with its sounds, looks for an
 * enemy along the aim, attaches the aim effect to it and queues the display.
 * Outside of the first-person view it lets the target and the sounds go.
 * The handle of the first sound is dropped, and the distance the ray cast gives back
 * is never read. The w of the aim direction is copied with the rest and not used here.
 * The results of the callback registrations are dropped.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    int bank;
    int sound;
} SOUND_ASSET_HANDLE;

typedef struct HoloMonocleAim {
    struct HoloMonocleAim *next;    /* 0x00 */
    struct HoloMonocleAim *previous; /* 0x04 */
    const void *vtable;             /* 0x08 */
    struct Moby *owner;             /* 0x0C */
    unsigned char savedFlag;        /* 0x10 */
} HoloMonocleAim;

typedef struct MonocleState {
    struct PLAYER *player;          /* 0x000 */
    float fov;                      /* 0x004 */
    float maxFov;                   /* 0x008 */
    struct Moby *target;            /* 0x00C */
    VEC3 targetPos;                 /* 0x010 */
    VEC3 weakPos[8];                /* 0x01C */
    unsigned char weakVisible[8];   /* 0x07C */
    char pad_084[0x1C];
    int unk_A0;                     /* 0x0A0 */
    unsigned int sound;             /* 0x0A4 */
    unsigned int zoomSound;         /* 0x0A8 */
    int lineTop[6];                 /* 0x0AC */
    float lineSpeed[6];             /* 0x0C4 */
    int unk_DC;                     /* 0x0DC */
    int unk_E0;                     /* 0x0E0 */
    unsigned int lastFrame;         /* 0x0E4 */
    int enemyIndex;                 /* 0x0E8 */
    unsigned int enemyVariant;      /* 0x0EC */
    HoloMonocleAim aim;             /* 0x0F0 */
    int lastCheckInfo;              /* 0x104 */
} MonocleState;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[4];
    void *anim;                     /* 0x48 */
    char pad_4C[0xC];
    MonocleState *state;            /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PlayerInput {
    char pad_00[0x14];
    unsigned int held;              /* 0x14 */
} PlayerInput;

typedef struct State {
    char pad_00[4];
} State;

typedef struct StateMachine {
    char pad_00[4];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x80];
    PlayerInput input;              /* 0x080 */
    char pad_098[0x1C8];
    Moby *moby;                     /* 0x260 */
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x124];
    unsigned char cameraMoving;     /* 0x38C */
    char pad_38D[3];
    VEC3 cameraPos;                 /* 0x390 */
    VEC3 cameraDir;                 /* 0x39C */
    char pad_3A8[0x304];
    unsigned int flags;             /* 0x6AC */
    char pad_6B0[0x4C];
    unsigned char monocleOn;        /* 0x6FC */
    char pad_6FD[0x3B7];
    StateMachine states;            /* 0xAB4 */
    char pad_AB8[0x14C];
    State gadgetState;              /* 0xC04 */
} PLAYER;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

struct tFontPrintWindowData;
struct tCALLBACKQUEUE_DATA;
struct DRAW_RenderContext;

extern PLAYER *g_pActivePlayer;
typedef struct FrameCounter {
    unsigned int count;             /* 0x00 */
} FrameCounter;

typedef struct SoundHandleRef {
    unsigned int handle;            /* 0x00 */
} SoundHandleRef;

extern FrameCounter g_frameCount;
extern SoundHandleRef G_invalidSoundHandle;
extern const SOUND_ASSET_HANDLE D_L01_003AFEB8[2];
extern const SOUND_ASSET_HANDLE D_L01_003AFEC8;
extern const VEC4 D_L01_002AC498;
extern struct tFontPrintWindowData D_L01_003B1DB8;
extern struct tFontPrintWindowData D_L01_003B1E10;
extern struct tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern float HoloMonocle_GetControlSpeedScale__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(PLAYER *player, float (*callback)(PLAYER *));
extern void HUD_HideAmmoCounter__FUi(unsigned int player);
extern void HUD_HideBoltCounter__FUi(unsigned int player);
extern void HUD_HideHealth__FUi(unsigned int player);
extern float CAMERA_GetFov__Fv(void);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void FIRSTPERSON_SetFov__FP6PLAYERf(PLAYER *player, float fov);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, int b);
extern float SOUND_GetVolume__FUi(unsigned int sound);
extern void SOUND_SetUserPitchVolumePan__FUifff(unsigned int sound, float pitch, float volume, float pan);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern void HUDSNIPERRANGE_Refresh__FfUiUc(float range, unsigned int unused, unsigned char frames);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC4 *from, const VEC4 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int HoloMonocle_TargetIsValid__FP4Moby(Moby *moby);
extern void HoloMonocle_ResetDetailTextBox__FP4Mobyb(Moby *self, int full);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(struct tFontPrintWindowData *window);
extern void DetachEffect__14HoloMonocleAimP4Moby(HoloMonocleAim *self, Moby *moby);
extern void Spawn__14HoloMonocleAimP4MobyT1(HoloMonocleAim *self, Moby *owner, Moby *target);
extern int HoloMonocle_GetEnemyIndex__FP4MobyPUi(Moby *moby, unsigned int *variant);
extern void HoloMonocle_PreRenderCallback__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *, void *), void *data, unsigned int flags);
extern void HoloMonocle_DefaultHUD__FPv(void *data);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(struct tCALLBACKQUEUE_DATA *queue, void (*callback)(void *), void *data);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void ClearWeakPoints(MonocleState *state)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        state->weakVisible[i] = 0;
    }
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC4 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Looks for the first surface a bullet from a point would hit. */
static __inline__ int CastRay(float *hit, const VEC4 *from, const VEC4 *direction, float length, const PLAYER *player, CollSurfaceInfo *info)
{
    *hit = 0.0f;
    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(hit, info, from, direction, length, 0x28, 0, player->moby, 0, 0);
}

static __inline__ int GetBit(unsigned int flags, int bit)
{
    return (flags >> bit) & 1;
}

void HoloMonocle_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    PLAYER *player = g_pActivePlayer;
    PlayerInput *input = &player->input;
    MonocleState *state = self->state;
    int active = FIRSTPERSON_IsActive__FP6PLAYER(player);
    int zooming;

    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer)) {
        self->flags |= 0x20;
    } else {
        self->flags &= ~0x20;
    }
    if (state->lastFrame == g_frameCount.count) {
        if (active) {
            player->monocleOn = 1;
        }
        return;
    }
    FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(player, HoloMonocle_GetControlSpeedScale__FP6PLAYER);
    ClearWeakPoints(state);
    zooming = 0;
    if (active) {
        float range = state->maxFov - 0.03f;
        float speed = (state->maxFov - state->fov) / range * (0.001f - 0.01f) + 0.01f;
        VEC4 from;
        VEC4 direction;
        CollSurfaceInfo info;
        float hit;

        HUD_HideAmmoCounter__FUi(5);
        HUD_HideBoltCounter__FUi(5);
        HUD_HideHealth__FUi(5);
        player->monocleOn = 1;
        if (state->fov == 0.0f) {
            state->maxFov = CAMERA_GetFov__Fv();
            state->fov = CAMERA_GetFov__Fv();
        }
        if (input->held & 0x200) {
            state->fov -= speed;
            if (state->fov < 0.03f) {
                state->fov = 0.03f;
            } else {
                zooming = 1;
            }
        } else if (input->held & 0x100) {
            state->fov += speed;
            if (state->fov > state->maxFov) {
                state->fov = state->maxFov;
            } else {
                zooming = 1;
            }
        } else if (input->held & 0x10) {
            FIRSTPERSON_ExitState__FP6PLAYERb(player, 0);
            return;
        }
        FIRSTPERSON_SetFov__FP6PLAYERf(player, state->fov);
        if (state->sound == G_invalidSoundHandle.handle) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(player->moby, &D_L01_003AFEB8[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(player->moby, &D_L01_003AFEB8[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            SOUND_SetUserPitchVolumePan__FUifff(state->sound, 1.0f, SOUND_GetVolume__FUi(state->sound), 0.0f);
        }
        if (zooming) {
            if (state->zoomSound == G_invalidSoundHandle.handle) {
                state->zoomSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(player->moby, &D_L01_003AFEC8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                SOUND_SetUserPitchVolumePan__FUifff(state->zoomSound, 1.0f, SOUND_GetVolume__FUi(state->zoomSound), 0.0f);
            }
        } else if (state->zoomSound != G_invalidSoundHandle.handle) {
            MOBY_StopSound__FUi(state->zoomSound);
            state->zoomSound = G_invalidSoundHandle.handle;
        }
        range = state->maxFov - 0.03f;
        HUDSNIPERRANGE_Refresh__FfUiUc((state->maxFov - state->fov) / range, 0xFF00FFFF, 2);
        direction = PLAYER_GetAimMatrix__FP6PLAYER(player)->forward;
        if (player->cameraMoving) {
            AddScaled(&from, &player->cameraPos, &player->cameraDir, 0.02f);
        } else {
            VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&from, &self->matrix, &D_L01_002AC498);
        }
        if (CastRay(&hit, &from, &direction, 40.0f, player, &info)
            && info.kind == 2
            && (info.moby->type->category == 1 || info.moby->type->category == 2)
            && HoloMonocle_TargetIsValid__FP4Moby(info.moby)) {
            self->timer = 3.0f;
            if (state->target != 0 && state->target->anim != 0 && state->target != info.moby) {
                HoloMonocle_ResetDetailTextBox__FP4Mobyb(self, 0);
                state->unk_A0 = 0;
                HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003B1DB8);
                HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003B1E10);
                DetachEffect__14HoloMonocleAimP4Moby(&state->aim, state->target);
            }
            state->enemyIndex = HoloMonocle_GetEnemyIndex__FP4MobyPUi(info.moby, &state->enemyVariant);
            if (state->enemyIndex != -1) {
                Moby *enemy = info.moby;

                if (enemy->anim != 0) {
                    if (state->target != enemy) {
                        state->target = enemy;
                        Spawn__14HoloMonocleAimP4MobyT1(&state->aim, self, enemy);
                    }
                } else {
                    state->target = enemy;
                    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(HoloMonocle_PreRenderCallback__FPC18DRAW_RenderContextPv, self, 0);
                }
            } else {
                state->target = 0;
                CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePostRender, HoloMonocle_DefaultHUD__FPv, self);
            }
        } else if (state->target != 0 && state->target->anim != 0) {
            self->timer -= deltaTime;
            if (self->timer <= 0.0f || !HoloMonocle_TargetIsValid__FP4Moby(state->target)) {
                DetachEffect__14HoloMonocleAimP4Moby(&state->aim, state->target);
                state->target = 0;
                CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePostRender, HoloMonocle_DefaultHUD__FPv, self);
            }
        } else {
            CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePostRender, HoloMonocle_DefaultHUD__FPv, self);
        }
    } else {
        if (state->target != 0 && state->target->anim != 0) {
            DetachEffect__14HoloMonocleAimP4Moby(&state->aim, state->target);
        }
        state->lastCheckInfo = 6;
        state->target = 0;
        if (state->fov != 0.0f) {
            state->fov = 0.0f;
        }
        if ((input->held & 0x40) && (player->abilities & 0x22) == 0x22 && !GetBit(player->flags, 5)) {
            SetActiveState__12StateMachineP5State(&player->states, &player->gadgetState);
        }
        if (state->sound != G_invalidSoundHandle.handle) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = G_invalidSoundHandle.handle;
        }
    }
    state->lastFrame = g_frameCount.count;
}
