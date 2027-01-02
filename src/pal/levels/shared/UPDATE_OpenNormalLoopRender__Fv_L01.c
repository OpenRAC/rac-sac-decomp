/* UPDATE_OpenNormalLoopRender__Fv -- 972 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Renders one frame of the normal game loop: the level, ties, shrubs, mobys, effects
 * and interface in layer order, with the expensive passes in profiler blocks.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FVector3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} FVector3;

typedef struct MATRIX4 {
    float right[4];                 /* 0x00 */
    float up[4];                    /* 0x10 */
    float forward[4];               /* 0x20 */
    float pos[4];                   /* 0x30 */
} MATRIX4;

typedef struct Sphere {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern unsigned char g_update_shadows;
extern unsigned char g_update_drawTies;
extern unsigned char g_update_deferredRender;
extern unsigned char g_update_levelPostRender;
extern unsigned char g_bRenderPlayerShadow;
extern unsigned long long D_L01_0024D650;
extern MATRIX4 g_cam_worldMat;
extern PLAYER *g_pActivePlayer;
extern char D_L01_00292B40[];       /* "NormalLoop_Render" */
extern char D_L01_00292C08[];       /* "MOBY_DrawOpaqueMobys" */
extern char D_L01_00292C20[];       /* "DR Layers 1-2" */
extern char D_L01_00292C30[];       /* "LWMODEL_RenderOpaque" */
extern char D_L01_00292C48[];       /* "MOBY_DrawAlphaMobys" */
extern char D_L01_00292C60[];       /* "DR Layers 3-4" */
extern char D_L01_00292C70[];       /* "SHRUB_DrawShrubs" */
extern char D_L01_00292C88[];       /* "HUD_render" */

extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern unsigned long long LEVEL_GetVisMask__Fv(void);
extern void MATERIAL_InvertCulling__Fb(int invert);
extern void RENDEREFFECT_RenderPlayerShadowMap__Fv(void);
extern void FOG_Update__Fv(void);
extern void DRAW_RenderBegin__Fv(void);
extern void DRAW_Render__F10DRAW_LayerT0(int first, int last);
extern void LEVEL_Render__Fv(void);
extern void TIE_DrawTies__FP14ScePspFVector3Ul(FVector3 *eye, unsigned long long visMask);
extern void SHRUB_DrawShrubs__FP14ScePspFVector3UlRC6Sphere16SHRUB_RenderType(
    FVector3 *eye, unsigned long long visMask, const Sphere *sphere, int renderType);
extern void MOBY_DrawOpaqueMobys__Fv(void);
extern void DR_Render__F11RP_PriorityT0(int first, int last);
extern void TIE_DrawShadowedTies__Fv(void);
extern void ACTOR_Render__Fv(void);
extern void LWMODEL_RenderOpaque__Fv(void);
extern void MOBY_DumpQueuedShadows__Fv(void);
extern void LEVEL_PostRender__Fv(void);
extern void MOBY_DrawAlphaMobys__Fv(void);
extern void LWMODEL_RenderTransparent__Fv(void);
extern void LWMODEL_PostRender__Fv(void);
extern void DR_Clear__Fv(void);
extern MATRIX4 *DISPLAY_GetViewMatrix__Fv(void);
extern void ALPHASORT_Render__FP7MATRIX4(MATRIX4 *view);
extern void RENDEREFFECT_DoPostProcessing__Ff(float dt);
extern int EngineConfig_ShadowMobys__Fv(void);
extern void MOBY_RenderAllEnemyShadowsNearPoint__FRC4VEC3f(const VEC3 *point, float radius);
extern void FX_DrawUnsorted__Fv(void);
extern void MOBY_DrawCallbackMobys__F15MobyRenderStage(int stage);
extern void HUD_Render__Fv(void);
extern void DEBUGDRAW_Render__Fv(void);
extern void LIGHT_Reset__Fv(void);

static __inline__ FVector3 *MatrixPosition(MATRIX4 *matrix)
{
    return (FVector3 *)matrix->pos;
}

void UPDATE_OpenNormalLoopRender__Fv(void)
{
    Sphere sphere;

    PROFILER_BeginBlock__FPCcUi(D_L01_00292B40, 0);
    D_L01_0024D650 = LEVEL_GetVisMask__Fv();
    MATERIAL_InvertCulling__Fb(0);
    if (g_update_shadows && g_bRenderPlayerShadow)
        RENDEREFFECT_RenderPlayerShadowMap__Fv();
    FOG_Update__Fv();
    DRAW_RenderBegin__Fv();
    DRAW_Render__F10DRAW_LayerT0(0, 1);
    LEVEL_Render__Fv();
    DRAW_Render__F10DRAW_LayerT0(2, 3);
    if (g_update_drawTies)
        TIE_DrawTies__FP14ScePspFVector3Ul(MatrixPosition(&g_cam_worldMat), D_L01_0024D650);
    DRAW_Render__F10DRAW_LayerT0(4, 5);
    if (g_pActivePlayer != 0) {
        sphere.x = g_pActivePlayer->pos.x;
        sphere.y = g_pActivePlayer->pos.y;
        sphere.z = g_pActivePlayer->pos.z;
        sphere.radius = 4.0f;
        SHRUB_DrawShrubs__FP14ScePspFVector3UlRC6Sphere16SHRUB_RenderType(
            MatrixPosition(&g_cam_worldMat), D_L01_0024D650, &sphere, 0);
    }
    DRAW_Render__F10DRAW_LayerT0(6, 7);

    PROFILER_BeginBlock__FPCcUi(D_L01_00292C08, 0);
    MOBY_DrawOpaqueMobys__Fv();
    PROFILER_EndBlock__FPCc(D_L01_00292C08);
    if (g_update_deferredRender) {
        PROFILER_BeginBlock__FPCcUi(D_L01_00292C20, 1);
        DR_Render__F11RP_PriorityT0(0, 1);
        PROFILER_EndBlock__FPCc(D_L01_00292C20);
    }
    TIE_DrawShadowedTies__Fv();
    ACTOR_Render__Fv();
    PROFILER_BeginBlock__FPCcUi(D_L01_00292C30, 0);
    LWMODEL_RenderOpaque__Fv();
    PROFILER_EndBlock__FPCc(D_L01_00292C30);
    if (g_update_shadows)
        MOBY_DumpQueuedShadows__Fv();
    DRAW_Render__F10DRAW_LayerT0(8, 9);
    if (g_update_levelPostRender)
        LEVEL_PostRender__Fv();

    PROFILER_BeginBlock__FPCcUi(D_L01_00292C48, 0);
    MOBY_DrawAlphaMobys__Fv();
    PROFILER_EndBlock__FPCc(D_L01_00292C48);
    if (g_update_deferredRender) {
        PROFILER_BeginBlock__FPCcUi(D_L01_00292C60, 1);
        DR_Render__F11RP_PriorityT0(2, 3);
        PROFILER_EndBlock__FPCc(D_L01_00292C60);
    }
    PROFILER_BeginBlock__FPCcUi(D_L01_00292C70, 0);
    SHRUB_DrawShrubs__FP14ScePspFVector3UlRC6Sphere16SHRUB_RenderType(
        MatrixPosition(&g_cam_worldMat), D_L01_0024D650, &sphere, 1);
    PROFILER_EndBlock__FPCc(D_L01_00292C70);
    LWMODEL_RenderTransparent__Fv();
    LWMODEL_PostRender__Fv();
    if (g_update_shadows)
        MOBY_DumpQueuedShadows__Fv();
    if (g_update_deferredRender)
        DR_Clear__Fv();
    ALPHASORT_Render__FP7MATRIX4(DISPLAY_GetViewMatrix__Fv());
    DRAW_Render__F10DRAW_LayerT0(10, 11);
    RENDEREFFECT_DoPostProcessing__Ff(1.0f / 25.0f);
    DRAW_Render__F10DRAW_LayerT0(13, 14);
    if (g_update_shadows && EngineConfig_ShadowMobys__Fv()) {
        VEC3 pos = g_pActivePlayer->pos;

        MOBY_RenderAllEnemyShadowsNearPoint__FRC4VEC3f(&pos, 32.0f);
    }
    FX_DrawUnsorted__Fv();
    DRAW_Render__F10DRAW_LayerT0(15, 19);
    DRAW_Render__F10DRAW_LayerT0(20, 23);
    DRAW_Render__F10DRAW_LayerT0(24, 27);
    MOBY_DrawCallbackMobys__F15MobyRenderStage(4);
    DRAW_Render__F10DRAW_LayerT0(28, 29);
    DRAW_Render__F10DRAW_LayerT0(30, 30);

    PROFILER_BeginBlock__FPCcUi(D_L01_00292C88, 0);
    HUD_Render__Fv();
    PROFILER_EndBlock__FPCc(D_L01_00292C88);
    DEBUGDRAW_Render__Fv();
    LIGHT_Reset__Fv();
    PROFILER_EndBlock__FPCc(D_L01_00292B40);
}
