/* ClankVehicleHover_UpdateAnim__FP4Moby -- 460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the animation of the hovering vehicle: fades to black after a crash, returns to
 * the idle animation, and looks behind at the press of a shoulder button.
 */

typedef struct VehicleVars {
    char pad0[0x74];
    int flags;
    char pad78[0x7C];
    int anim;
    char padF8[0xE0];
    int idleTimer;
} VehicleVars;

typedef struct Moby {
    char pad0[0x58];
    VehicleVars *vars;
} Moby;

typedef struct PLAYER {
    char pad0[0x98];
    unsigned int controller;
} PLAYER;

typedef struct SOUND_ASSET_HANDLE { int handle; } SOUND_ASSET_HANDLE;
extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE g_rssSoundHandle[];
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int blend);
extern void ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(Moby *moby, int anim, float blend);
extern int CONTROLLER_GetWorldButtonL__FUi(unsigned int controller);
extern int CONTROLLER_GetWorldButtonR__FUi(unsigned int controller);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

void ClankVehicleHover_UpdateAnim__FP4Moby(Moby *moby)
{
    VehicleVars *vars = moby->vars;

    if (vars->flags & 2) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv())
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(g_pActivePlayer);
        return;
    }
    vars->idleTimer--;
    switch (vars->anim) {
    case 6:
    case 7:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            vars->idleTimer = 12;
            vars->flags &= ~1;
            ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, 1, 0.1f);
        }
        break;
    case 4:
    case 5:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, 1, 0.1f);
        break;
    case 1: {
        PLAYER *player = g_pActivePlayer;

        if (CONTROLLER_GetWorldButtonL__FUi(player->controller)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(g_rssSoundHandle, 8), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, 4, 0.1f);
        } else if (CONTROLLER_GetWorldButtonR__FUi(player->controller)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(g_rssSoundHandle, 8), 1.0f, 1.0f, 1, 1.0f, 0, 0);
            ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, 5, 0.1f);
        }
        break;
    }
    case 2:
    case 3:
        break;
    }
}
