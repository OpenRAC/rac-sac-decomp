/* GiantQwarkChargePad_Update__FP4Mobyf -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Charges the mega blaster of the player while he stands on the pad, fades the
 * two glow levels in and out, keeps the pad and charge sounds running and asks
 * for the glow to be drawn while it is visible.
 */

typedef struct VEC3 {
    float x, y, z;                          /* 0x00 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    int bank;                               /* 0x00 */
    int index;                              /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct ChargePadState {
    float padGlow;                          /* 0x00 */
    float beamGlow;                         /* 0x04 */
    int padSound;                           /* 0x08 */
    int chargeSound;                        /* 0x0C */
} ChargePadState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    ChargePadState *state;                  /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x228];
    unsigned int abilities;                 /* 0x264 */
} PLAYER;

struct DRAW_RenderContext;

extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L05_00336BD8;
extern SOUND_ASSET_HANDLE D_L05_00336BE0;

extern int GCP_ChargeMegaBlaster__FP6PLAYER(PLAYER *player);
extern float GCP_GetMegaBlasterCharge__FP6PLAYER(PLAYER *player);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h, const VEC3 *pos,
    float volume, float pitch, int a, float b, float c, float d);
extern void SOUND_SetPitchScale__FUif(unsigned int handle, float scale);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void GiantQwarkChargePad_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const struct DRAW_RenderContext *, void *), void *data, unsigned int flags);

/* The asset is passed by value, which hands the callee a copy. */
static __inline__ int IsAssetValid(const SOUND_ASSET_HANDLE *asset)
{
    SOUND_ASSET_HANDLE copy = *asset;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&copy);
}

void GiantQwarkChargePad_Update__FP4Mobyf(Moby *self, float dt)
{
    int onPad = 0;
    PLAYER *player = g_pActivePlayer;
    ChargePadState *state = self->state;

    if (player->abilities & 2) {
        float dx = player->pos.x - self->pos.x;
        float dz = player->pos.z - self->pos.z;

        if (dx * dx + dz * dz <= 36.0f) {
            onPad = 1;
        }
    }
    if (onPad) {
        int charging = GCP_ChargeMegaBlaster__FP6PLAYER(player);

        if (state->padGlow < 1.0f) {
            state->padGlow += 0.1f;
            if (state->padGlow > 1.0f) {
                state->padGlow = 1.0f;
            }
        } else {
            state->beamGlow += 0.1f;
            if (state->beamGlow > 1.0f) {
                state->beamGlow = 1.0f;
            }
        }
        if (!SOUND_IsHandleValid__FUi(state->padSound) && IsAssetValid(&D_L05_00336BD8)) {
            state->padSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L05_00336BD8, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        if (charging) {
            if (!SOUND_IsHandleValid__FUi(state->chargeSound) && IsAssetValid(&D_L05_00336BE0)) {
                state->chargeSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                    &D_L05_00336BE0, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            } else {
                SOUND_SetPitchScale__FUif(state->chargeSound, GCP_GetMegaBlasterCharge__FP6PLAYER(player) + 1.0f);
            }
        } else if (SOUND_IsHandleValid__FUi(state->chargeSound)) {
            SOUND_StopPositionalSound__FUib(state->chargeSound, 0);
            state->chargeSound = G_invalidSoundHandle;
        }
    } else {
        if (state->beamGlow > 0.1f) {
            state->beamGlow -= 0.1f;
            if (state->beamGlow < 0.1f) {
                state->beamGlow = 0.1f;
            }
        } else {
            state->padGlow -= 0.1f;
            if (state->padGlow < 0.1f) {
                state->padGlow = 0.1f;
            }
        }
        if (SOUND_IsHandleValid__FUi(state->padSound)) {
            SOUND_StopPositionalSound__FUib(state->padSound, 0);
            state->padSound = G_invalidSoundHandle;
        }
        if (SOUND_IsHandleValid__FUi(state->chargeSound)) {
            SOUND_StopPositionalSound__FUib(state->chargeSound, 0);
            state->chargeSound = G_invalidSoundHandle;
        }
    }
    if (state->padGlow > 0.1f || state->beamGlow > 0.1f) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            GiantQwarkChargePad_Draw__FPC18DRAW_RenderContextPv, self, 0);
    }
}
