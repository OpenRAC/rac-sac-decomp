/* func_L01_027890 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one frame of a minigame: input, the minigame moby, sound from the listener in use,
 * then drawing.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

extern const char D_L01_00292BF8[];       /* "SND_Update" */
extern Moby *D_L01_0024D630;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern MATRIX4 g_cam_worldMat;
extern PLAYER *g_pActivePlayer;

extern void CONTROLLER_Update__Fv(void);
extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void DRAW_BeginUpdate__Fv(void);
extern void MOBY_UpdateMinigame__FP4Moby(Moby *moby);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDDIAG_Update__FUi(unsigned int value);
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void DRAW_EndUpdate__Fv(void);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void DRAW_PostUpdate__Fv(void);
extern void DRAW_RenderBegin__Fv(void);
extern void DRAW_Render__F10DRAW_LayerT0(int first, int last);
extern void HUDDIAG_Render__Fv(void);
extern void SYSTEM_EndFrame__Fv(void);

void func_L01_027890(void)
{
    CONTROLLER_Update__Fv();
    UPDATE_BeginFrame__Fb(1);
    DRAW_BeginUpdate__Fv();
    MOBY_UpdateMinigame__FP4Moby(D_L01_0024D630);
    HUDDIAG_Update__FUi(CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4));
    PROFILER_BeginBlock__FPCcUi(D_L01_00292BF8, 0);
    if (g_update_listener_override)
        SOUND_Update__FPC7MATRIX4T0(&g_update_listener_overrideMat, &g_update_listener_overrideMat);
    else
        SOUND_Update__FPC7MATRIX4T0((const MATRIX4 *)g_pActivePlayer, &g_cam_worldMat);
    PROFILER_EndBlock__FPCc(D_L01_00292BF8);
    DRAW_EndUpdate__Fv();
    UPDATE_UpdateNoLcdDimming__Fv();
    DRAW_PostUpdate__Fv();
    DRAW_RenderBegin__Fv();
    DRAW_Render__F10DRAW_LayerT0(0x1A, 0x1E);
    HUDDIAG_Render__Fv();
    SYSTEM_EndFrame__Fv();
}
