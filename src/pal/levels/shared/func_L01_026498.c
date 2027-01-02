/* func_L01_026498 -- 784 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one frame of the normal game loop: updates every subsystem in order,
 * applies the camera to the display and counts down to a pending mode change.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct PLAYER {
    MATRIX4 matrix;
} PLAYER;

extern unsigned char g_update_shadows;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern MATRIX4 g_cam_worldMat;
extern PLAYER *g_pActivePlayer;
extern int D_L01_0024D63C;
extern int D_L01_0024D640;

extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void MATERIAL_Update__Ff(float dt);
extern void MOBY_UpdateMobys__Ff(float dt);
extern void PLAYER_Update__Ff(float dt);
extern void MOBY_AnimateMobys__Ff(float dt);
extern void CURSOR_Update__Ff(float dt);
extern void PAR_UpdateOnly__F10DRAW_LayerT0(int first, int last);
extern void PAR_UpdateAndTesselate__F10DRAW_LayerT0b(int first, int last, unsigned char paused);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *listener, const MATRIX4 *camera);
extern void CHEAT_GetClipMatrix__FP7MATRIX4T0(MATRIX4 *a, MATRIX4 *b);
extern void DRAW_ApplyDisplay__FPC7MATRIX4N20(const MATRIX4 *a, const MATRIX4 *b, const MATRIX4 *c);
extern void TIMER_Update__Fv(void);
extern void UPDATE_MissionsStates__Fv(void);
extern void UPDATE_FocusHacks__Fv(void);
extern void CONTROLLER_Update__Fv(void);
extern void FOG_PreUpdate__Fv(void);
extern void CAMERA_PreUpdate__Fv(void);
extern void LWMODEL_PreUpdate__Fv(void);
extern void PLAYER_PreUpdate__Fv(void);
extern void LWSHRAPNEL_PreUpdate__Fv(void);
extern void DRAW_BeginUpdate__Fv(void);
extern void FX_Start__Fv(void);
extern void DEBUGDRAW_ClearPools__Fv(void);
extern void func_L01_027870(void);
extern void BREAKABLE_Update__Fv(void);
extern void FIRECRACKER_Update__Fv(void);
extern void ACTOR_Update__Fv(void);
extern void MOBY_PostUpdateMobys__Fv(void);
extern void ACTOR_PostUpdate__Fv(void);
extern void FX_Finish__Fv(void);
extern void CAMERA_Update__Fv(void);
extern void CAMSHAKE_Update__Fv(void);
extern void LEVEL_Update__Fv(void);
extern void LWSHRAPNEL_PostUpdate__Fv(void);
extern void DRAW_EndUpdate__Fv(void);
extern void HUD_Update__Fv(void);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void CAMERA_CommitToDisplay__Fv(void);
extern void ANIM_SwapJointMatrixBuffers__Fv(void);
extern void ACTOR_Animate__Fv(void);
extern void MOBY_PreDrawMobys__Fv(void);
extern void EffectsManager_RenderEffects__Fv(void);
extern void DRAW_PostUpdate__Fv(void);
extern void CHEAT_Update__Fv(void);
extern void AudioEvent_Update__Fv(void);

void func_L01_026498(void)
{
    MATRIX4 view;
    MATRIX4 clip;

    g_update_shadows = 1;
    TIMER_Update__Fv();
    UPDATE_MissionsStates__Fv();
    UPDATE_FocusHacks__Fv();
    PROFILER_BeginBlock__FPCcUi("NormalLoop_Update", 0);
    if (!UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        CONTROLLER_Update__Fv();
    }
    FOG_PreUpdate__Fv();
    CAMERA_PreUpdate__Fv();
    LWMODEL_PreUpdate__Fv();
    PLAYER_PreUpdate__Fv();
    LWSHRAPNEL_PreUpdate__Fv();
    DRAW_BeginUpdate__Fv();
    MATERIAL_Update__Ff(1.0f / 25.0f);
    FX_Start__Fv();
    DEBUGDRAW_ClearPools__Fv();
    func_L01_027870();
    PROFILER_BeginBlock__FPCcUi("MOBY_Update", 0);
    MOBY_UpdateMobys__Ff(1.0f / 25.0f);
    PROFILER_EndBlock__FPCc("MOBY_Update");
    BREAKABLE_Update__Fv();
    FIRECRACKER_Update__Fv();
    ACTOR_Update__Fv();
    MOBY_PostUpdateMobys__Fv();
    ACTOR_PostUpdate__Fv();
    PROFILER_BeginBlock__FPCcUi("PLAYER_Update", 0);
    PLAYER_Update__Ff(1.0f / 25.0f);
    PROFILER_EndBlock__FPCc("PLAYER_Update");
    PROFILER_BeginBlock__FPCcUi("MOBY_AnimateMobys", 0);
    MOBY_AnimateMobys__Ff(1.0f / 25.0f);
    PROFILER_EndBlock__FPCc("MOBY_AnimateMobys");
    PAR_UpdateOnly__F10DRAW_LayerT0(0, 29);
    FX_Finish__Fv();
    PROFILER_BeginBlock__FPCcUi("CAMERA_Update", 0);
    CAMERA_Update__Fv();
    CAMSHAKE_Update__Fv();
    PROFILER_EndBlock__FPCc("CAMERA_Update");
    PROFILER_BeginBlock__FPCcUi("LEVEL_Update", 0);
    LEVEL_Update__Fv();
    PROFILER_EndBlock__FPCc("LEVEL_Update");
    LWSHRAPNEL_PostUpdate__Fv();
    DRAW_EndUpdate__Fv();
    PROFILER_BeginBlock__FPCcUi("HUD_update", 0);
    HUD_Update__Fv();
    PROFILER_EndBlock__FPCc("HUD_update");
    PROFILER_BeginBlock__FPCcUi("SND_Update", 0);
    if (g_update_listener_override) {
        SOUND_Update__FPC7MATRIX4T0(&g_update_listener_overrideMat, &g_update_listener_overrideMat);
    } else {
        SOUND_Update__FPC7MATRIX4T0(&g_pActivePlayer->matrix, &g_cam_worldMat);
    }
    PROFILER_EndBlock__FPCc("SND_Update");
    UPDATE_UpdateNoLcdDimming__Fv();
    CAMERA_CommitToDisplay__Fv();
    CHEAT_GetClipMatrix__FP7MATRIX4T0(&view, &clip);
    DRAW_ApplyDisplay__FPC7MATRIX4N20(&g_cam_worldMat, &view, &clip);
    CURSOR_Update__Ff(1.0f / 25.0f);
    ANIM_SwapJointMatrixBuffers__Fv();
    ACTOR_Animate__Fv();
    MOBY_PreDrawMobys__Fv();
    PAR_UpdateAndTesselate__F10DRAW_LayerT0b(0, 29, 0);
    EffectsManager_RenderEffects__Fv();
    DRAW_PostUpdate__Fv();
    CHEAT_Update__Fv();
    AudioEvent_Update__Fv();
    if (D_L01_0024D63C == 0 || --D_L01_0024D63C == 0) {
        if (D_L01_0024D640 != 0) {
            D_L01_0024D63C = 0;
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(5, 0);
        }
    }
    PROFILER_EndBlock__FPCc("NormalLoop_Update");
}
