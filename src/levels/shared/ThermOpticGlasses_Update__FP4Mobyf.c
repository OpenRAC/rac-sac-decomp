/* ThermOpticGlasses_Update__FP4Mobyf -- 1700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the thermo-optic glasses: puts the shades up or down, zooms the
 * first-person view with its sounds, moves the shutter when a picture is taken
 * and starts the decoding of the picture. The button that closes the finished
 * picture shows the help text that goes with the number of alien codes found.
 * Outside of the first-person view it lets the decoding, the zoom and the
 * sound go. The handle of the first sound, the results of the help calls and
 * the result of the callback registration are dropped.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct SOUND_ASSET_HANDLE {
    int bank;
    int sound;
} SOUND_ASSET_HANDLE;

typedef struct GlassesState {
    char pad_00[4];
    struct Moby *target;            /* 0x04 */
    float fov;                      /* 0x08 */
    float maxFov;                   /* 0x0C */
    float shutter;                  /* 0x10 */
    int shutterState;               /* 0x14 */
    float shades;                   /* 0x18 */
    char pad_1C[8];
    unsigned int sound;             /* 0x24 */
    unsigned int zoomSound;         /* 0x28 */
    char pad_2C;
    unsigned char oldPicture;       /* 0x2D */
    char pad_2E[0x36];
    unsigned int lastFrame;         /* 0x64 */
} GlassesState;

typedef struct Moby {
    VEC4 matrix[4];                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    GlassesState *state;            /* 0x58 */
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
    char pad_098[0x1CC];
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x444];
    unsigned int flags;             /* 0x6AC */
    char pad_6B0[0x4C];
    unsigned char glassesOn;        /* 0x6FC */
    char pad_6FD[0x3B7];
    StateMachine states;            /* 0xAB4 */
    char pad_AB8[0x14C];
    State gadgetState;              /* 0xC04 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;     /* 0x42 */
} GlobalVars;

struct tCALLBACKQUEUE_DATA;
extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern unsigned int g_frameCount;
extern unsigned int G_invalidSoundHandle;
extern int G_levelId;
extern struct tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender;
extern const SOUND_ASSET_HANDLE D_L01_003B0D88[2];
extern const SOUND_ASSET_HANDLE D_L01_003B0D98;
extern const SOUND_ASSET_HANDLE D_L01_003B0DB0;
extern const char D_L01_002A9CD0[];
extern const char D_L01_002A9CE0[];
extern const char D_L01_002A9CF8[];
extern const char D_L01_002A9D08[];
extern void FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(PLAYER *player, float (*callback)(PLAYER *));
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(struct tCALLBACKQUEUE_DATA *queue, void (*callback)(void *), void *data);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern float ThermOpticGlasses_GetControlSpeedScale__FP6PLAYER(PLAYER *player);
extern void HUD_HideAmmoCounter__FUi(unsigned int player);
extern void HUD_HideBoltCounter__FUi(unsigned int player);
extern void HUD_HideHealth__FUi(unsigned int player);
extern float CAMERA_GetFov__Fv(void);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void FIRSTPERSON_SetFov__FP6PLAYERf(PLAYER *player, float fov);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char number, int flag);
extern float SOUND_GetVolume__FUi(unsigned int sound);
extern void SOUND_SetUserPitchVolumePan__FUifff(unsigned int sound, float pitch, float volume, float pan);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int context);
extern void MOBY_SetEnemyCanUpdate__Fb(unsigned char canUpdate);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void ThermOpticGlasses_ScreenColor__Ff(float strength);
extern void ThermOpticGlasses_InitDecode__FP4Moby(Moby *moby);
extern void ThermOpticGlasses_DrawDecodeBackground__Fv(void);
extern void ThermOpticGlasses_DrawDecoding__FP4Moby(Moby *moby);
extern void ThermOpticGlasses_PhotoOp__FPv(void *data);
extern int GLOBALVARS_CheckAllAlienCodeBeenFound__Fv(void);
extern int GLOBALVARS_GetTotalAlienCodeCount__FUi(int level);
extern int GLOBALVARS_GetFoundAlienCodeCount__FUi(unsigned int level);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int onlyIfOn, int flag);

/* The zoom slows down as the view gets narrower. */
static __inline__ void GetZoomSpeed(float *speed, const GlassesState *state)
{
    *speed = (state->maxFov - state->fov) / (state->maxFov - 0.03f) * (0.001f - 0.01f) + 0.01f;
}

static __inline__ int GetBit(unsigned int flags, int bit)
{
    return (flags >> bit) & 1;
}

void ThermOpticGlasses_Update__FP4Mobyf(Moby *self, float deltaTime)
{
#define SHOW_HELP(text, id, onlyIfOn)                                              \
    do {                                                                            \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, onlyIfOn, 0);            \
    } while (0)
    PLAYER *player = g_pActivePlayer;
    PlayerInput *input = &player->input;
    GlassesState *state = self->state;
    int active;
    int zooming;

    FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(player, ThermOpticGlasses_GetControlSpeedScale__FP6PLAYER);
    active = FIRSTPERSON_IsActive__FP6PLAYER(player);
    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer)) {
        self->flags |= 0x20;
    } else {
        self->flags &= ~0x20;
    }
    if (state->lastFrame != g_frameCount) {
        self->timer += 1.0f;
        if (self->timer > 10000.0f) {
            self->timer = 0.0f;
        }
    }
    zooming = 0;
    if (active) {
        state->shades += 0.1f;
        if (state->shades > 1.0f) {
            state->shades = 1.0f;
        }
        HUD_HideAmmoCounter__FUi(5);
        HUD_HideBoltCounter__FUi(5);
        HUD_HideHealth__FUi(5);
        player->glassesOn = 1;
        if (state->fov == 0.0f) {
            state->maxFov = CAMERA_GetFov__Fv();
            state->fov = CAMERA_GetFov__Fv();
        }
        if (self->mode == 0) {
            float speed;

            GetZoomSpeed(&speed, state);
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
                state->shutterState = 0;
                return;
            }
        }
        FIRSTPERSON_SetFov__FP6PLAYERf(player, state->fov);
        if (state->sound == G_invalidSoundHandle) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0D88[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0D88[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            SOUND_SetUserPitchVolumePan__FUifff(state->sound, 1.0f, SOUND_GetVolume__FUi(state->sound), 0.0f);
        }
        if (zooming) {
            if (state->zoomSound == G_invalidSoundHandle) {
                state->zoomSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0D98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                SOUND_SetUserPitchVolumePan__FUifff(state->zoomSound, 1.0f, SOUND_GetVolume__FUi(state->zoomSound), 0.0f);
            }
        } else if (state->zoomSound != G_invalidSoundHandle) {
            MOBY_StopSound__FUi(state->zoomSound);
            state->zoomSound = G_invalidSoundHandle;
        }
    } else {
        if (self->mode != 0) {
            state->target = 0;
            CONTROLLER_SetActiveContext__FUi(2);
            MOBY_SetEnemyCanUpdate__Fb(1);
            self->mode = 0;
        }
        state->shades -= 0.1f;
        if (state->shades < 0.0f) {
            state->shades = 0.0f;
        }
        if (state->fov != 0.0f) {
            state->fov = 0.0f;
        }
        if (((input->held & 0x40) || (pGV->altControls && (input->held & 0x200)))
            && (player->abilities & 0x22) == 0x22 && !GetBit(player->flags, 5)) {
            SetActiveState__12StateMachineP5State(&player->states, &player->gadgetState);
        }
        if (state->sound != G_invalidSoundHandle) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = G_invalidSoundHandle;
        }
    }
    ThermOpticGlasses_ScreenColor__Ff(state->shades);
    if (state->shutterState == 1) {
        state->shutter += 0.2f;
        if (state->shutter >= 1.0f) {
            state->shutter = 1.0f;
            state->shutterState = 2;
            if (!state->oldPicture) {
                ThermOpticGlasses_InitDecode__FP4Moby(self);
                self->mode = 1;
            } else {
                self->mode = 2;
            }
            MOBY_SetEnemyCanUpdate__Fb(0);
            CONTROLLER_SetActiveContext__FUi(0x800);
        }
    } else if (state->shutterState == 2) {
        state->shutter -= 0.3f;
        if (state->shutter <= 0.0f) {
            state->shutter = 0.0f;
            state->shutterState = 0;
        }
    }
    if (self->mode != 0 && state->target != 0) {
        unsigned int pressed;

        ThermOpticGlasses_DrawDecodeBackground__Fv();
        ThermOpticGlasses_DrawDecoding__FP4Moby(self);
        pressed = CONTROLLER_GetButtonsPressed__FUi(0x800);
        if (self->mode == 2 && (pressed & 0x80)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0DB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            CONTROLLER_SetActiveContext__FUi(2);
            if (state->oldPicture) {
                state->oldPicture = 0;
            } else if (GLOBALVARS_CheckAllAlienCodeBeenFound__Fv()) {
                SHOW_HELP(D_L01_002A9CD0, -0xB6, 0);
            } else if (GLOBALVARS_GetTotalAlienCodeCount__FUi(G_levelId) == GLOBALVARS_GetFoundAlienCodeCount__FUi(G_levelId)) {
                HUDHELP_ForgetHelpWasShown__Fi(-0xB8);
                SHOW_HELP(D_L01_002A9CE0, -0xB8, 0);
            } else if (!HUDHELP_WasShown__Fi(-0xDF)) {
                SHOW_HELP(D_L01_002A9CF8, -0xDF, 1);
            } else {
                HUDHELP_ForgetHelpWasShown__Fi(-0x187);
                SHOW_HELP(D_L01_002A9D08, -0x187, 0);
            }
            self->mode = 0;
            MOBY_SetEnemyCanUpdate__Fb(1);
            state->target = 0;
        }
    }
    if (state->lastFrame != g_frameCount) {
        CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePostRender, ThermOpticGlasses_PhotoOp__FPv, self);
    }
    state->lastFrame = g_frameCount;
}
