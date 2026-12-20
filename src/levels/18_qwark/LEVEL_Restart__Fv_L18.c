/* LEVEL_Restart__Fv_L18 -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops sound and video, resets the level's runtime systems, restores the
 * saved level variables and refreshes the moby update pass.
 *
 * Adapted from rac-sac-decomp src/levels/shared/LEVEL_Restart__Fv_L01.c.
 */

extern void SOUND_StopSoundsImmediate__Fv(void);
extern void VID_Terminate__Fv(void);
extern void LevelMusic_StopVO__Fb(int stop);
extern void SNDSTREAM_StopAll__Fv(void);
extern void DYNAGRID_Reset__Fv(void);
extern void GLOBALVARS_RestoreLevelData__FUi(unsigned int level);
extern void *FastMemCopy__FPvPCvUi(void *destination, const void *source, unsigned int words);
extern void LEVEL_InitDifficulty__Fv(void);
extern void PLAYER_Init__Fv(void);
extern void TARGET_Init__Fv(void);
extern void CAMERA_Reset__Fv(void);
extern void CAMDRIVER_Reset__Fv(void);
extern void CAMSHAKE_Reset__Fv(void);
extern void DRAW_Reset__Fv(void);
extern void ACTOR_Reset__Fv(void);
extern void PAR_Reset__Fv(void);
extern void CURSOR_Init__Fv(void);
extern void EffectsManager_ResetEffects__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void func_L18_020F58(void);
extern void func_L18_0212D0(void);
extern void BREAKABLE_Reset__Fv(void);
extern void LWSHRAPNEL_Reset__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void MOBY_FixLinks__Fv(void);
extern void MOBY_InitMobys__Fv(void);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void HUD_Init__FP4VEC4(void *v);
extern void AudioEvent_Reset__Fv(void);
extern void GadgetBotGlobal_Init__Fv(void);
extern void UPDATE_DeferRender__Fv(void);
extern void MOBY_UpdateMobys__Ff(float dt);
extern char *g_pActivePlayer;
extern int G_levelId;
extern char G_LevelVars[];
extern char G_LevelSaved[];
extern unsigned int D_L18_001F5B94;
extern unsigned int D_L18_002B9190[8];

void LEVEL_Restart__Fv(void)
{
    unsigned int i;

    SOUND_StopSoundsImmediate__Fv();
    VID_Terminate__Fv();
    LevelMusic_StopVO__Fb(1);
    SOUND_StopSoundsImmediate__Fv();
    SNDSTREAM_StopAll__Fv();

    D_L18_001F5B94 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_L18_002B9190[i] = 0xFFFFFFFF;
    }

    DYNAGRID_Reset__Fv();
    GLOBALVARS_RestoreLevelData__FUi(G_levelId);
    FastMemCopy__FPvPCvUi(G_LevelVars, G_LevelSaved, 1);
    LEVEL_InitDifficulty__Fv();
    PLAYER_Init__Fv();
    TARGET_Init__Fv();
    CAMERA_Reset__Fv();
    CAMDRIVER_Reset__Fv();
    CAMSHAKE_Reset__Fv();
    DRAW_Reset__Fv();
    ACTOR_Reset__Fv();
    PAR_Reset__Fv();
    CURSOR_Init__Fv();
    EffectsManager_ResetEffects__Fv();
    CONTROLLER_SetActiveContext__FUi(2);
    func_L18_020F58();
    func_L18_0212D0();
    BREAKABLE_Reset__Fv();
    LWSHRAPNEL_Reset__Fv();
    RENDEREFFECT_Reset__Fv();
    MOBY_FixLinks__Fv();
    MOBY_InitMobys__Fv();
    MOBY_SetEnemyCanUpdate__Fb(1);
    HUD_Init__FP4VEC4(g_pActivePlayer + 0x30);
    AudioEvent_Reset__Fv();
    GadgetBotGlobal_Init__Fv();
    UPDATE_DeferRender__Fv();
    MOBY_UpdateMobys__Ff(0.0f);
}
