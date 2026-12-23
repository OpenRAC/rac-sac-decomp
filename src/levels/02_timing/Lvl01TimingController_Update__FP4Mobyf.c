/* Lvl01TimingController_Update__FP4Mobyf -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the interface hidden and the controls and camera locked during the timing
 * sections, updates the flares, and places the sound listener at the camera.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct FLARE_ClusterConfig {
    char pad_00[4];
} FLARE_ClusterConfig;

typedef struct FlareConfig {
    unsigned int texture;           /* 0x00 */
    unsigned int material;          /* 0x04 */
    FLARE_ClusterConfig cluster;    /* 0x08 */
    char pad_0C[0x94];
} FlareConfig;

struct Moby;

typedef struct TimingControllerParams {
    char pad_00[4];
    struct Moby *section;           /* 0x04 */
} TimingControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    TimingControllerParams *params; /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x373];
    unsigned char unk_373;          /* 0x373 */
} PLAYER;

extern FlareConfig g_AttentionGetter_flareConfig[];
extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;

extern void LEVEL_RequestRestart__Fv(void);
extern void SCRNMAINMENU_SetRestartCB__FPFv_v(void (*callback)(void));
extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(void *cluster, const FLARE_ClusterConfig *config, int count);
extern void Lvl01TimingController_DrawCallback__FPC18DRAW_RenderContextPv(const void *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const void *context, void *data), void *data, unsigned int order);
extern void HUD_HideBoltCounter__FUi(unsigned int frames);
extern void HUD_HideAmmoCounter__FUi(unsigned int frames);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int frames);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern int CONTROLLER_GetActiveContext__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

static __inline__ void UpdateFlares(void *flares, const FlareConfig *config, int count)
{
    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(flares, &config->cluster, count);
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

void Lvl01TimingController_Update__FP4Mobyf(Moby *self, float dt)
{
    void *flares = self->state;

    if ((self->params->section->flags & 1) == 0) {
        SCRNMAINMENU_SetRestartCB__FPFv_v(LEVEL_RequestRestart__Fv);
    }
    UpdateFlares(flares, g_AttentionGetter_flareConfig, 2);
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
        Lvl01TimingController_DrawCallback__FPC18DRAW_RenderContextPv, self, 0);
    HUD_HideBoltCounter__FUi(50);
    HUD_HideAmmoCounter__FUi(50);
    SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
    CAMDRIVER_EnableControl__Fb(0);
    g_pActivePlayer->unk_373 = 1;
    if (GetCameraMatrix() != 0) {
        OverrideListener(GetCameraMatrix());
    }
    if (CONTROLLER_GetActiveContext__Fv() != 0) {
        CONTROLLER_SetActiveContext__FUi(0x80);
    }
}
