/* OperaLaserQwark_Update__FP4Mobyf -- 400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drives Qwark's laser eyes: while they fire, holds the camera back, fades the
 * beam in and drains the charge; when idle, starts them at a full charge.
 * Refreshes the charge meter during the second verse.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct QwarkLaserEyes {
    char pad_00[0x14C];
} QwarkLaserEyes;

typedef struct OperaLaserQwarkState {
    float charge;                   /* 0x000 */
    QwarkLaserEyes eyes;            /* 0x004 */
    int sound;                      /* 0x150 */
} OperaLaserQwarkState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    OperaLaserQwarkState *state;    /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float intensity;                /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct DRAW_RenderContext DRAW_RenderContext;

extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L18_0034AFB0;

extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void OperaLaserQwark_DrawLaserBursts__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const DRAW_RenderContext *, void *), void *data, unsigned int flags);
extern void OperaLaserQwark_Stop__Fv(void);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int flag);
extern void Start__14QwarkLaserEyesP4Moby(QwarkLaserEyes *self, Moby *moby);
extern int OperaController_GetCurrentVerse__Fv(void);
extern void HUDMOOTATOR_Refresh__FfUcf(float charge, unsigned char slot, float time);

void OperaLaserQwark_Update__FP4Mobyf(Moby *moby, float dt)
{
    OperaLaserQwarkState *state = moby->state;

    if (moby->mode == 1) {
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(15.0f, 10, 0.25f, 0);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(4.0f, 10, 0.25f, 0);
        moby->intensity += 1.0f / (0.5f * 25.0f);
        if (moby->intensity > 1.0f)
            moby->intensity = 1.0f;
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(OperaLaserQwark_DrawLaserBursts__FPC18DRAW_RenderContextPv, moby, 0);
        state->charge -= 1.0f / 125.0f;
        if (state->charge <= 0.0f)
            OperaLaserQwark_Stop__Fv();
    } else if (moby->mode == 0) {
        if (state->charge >= 1.0f) {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(g_pActivePlayer->moby, &D_L18_0034AFB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            Start__14QwarkLaserEyesP4Moby(&state->eyes, moby);
            moby->mode = 1;
            moby->intensity = 0.0f;
        }
    }
    if (OperaController_GetCurrentVerse__Fv() == 2)
        HUDMOOTATOR_Refresh__FfUcf(state->charge, 2, 0.0001f);
}
