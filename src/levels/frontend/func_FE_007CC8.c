/* func_FE_007CC8 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates one frame of the normal game loop of the front end: the controller, the HUD,
 * the sound listener, the camera, and the countdown that opens the weapon level-up mode.
 * The countdown is set to zero once more although it is already zero there, and the
 * result of the HUD update is dropped.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

extern unsigned char g_update_shadows;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern MATRIX4 g_cam_worldMat;
extern int D_FE_000F04C8;
extern int D_FE_000F04CC;
extern const char D_FE_00114BB0[];
extern const char D_FE_00114BC8[];
extern const char D_FE_00114BD8[];

extern void UPDATE_FocusHacks__Fv(void);
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void CONTROLLER_Update__Fv(void);
extern int HUD_Update__Fv(void);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *position, const MATRIX4 *orientation);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void CAMERA_CommitToDisplay__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void func_FE_007CC8(void)
{
    g_update_shadows = 1;
    UPDATE_FocusHacks__Fv();
    PROFILER_BeginBlock__FPCcUi(D_FE_00114BB0, 0);
    if (!UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6))
        CONTROLLER_Update__Fv();
    PROFILER_BeginBlock__FPCcUi(D_FE_00114BC8, 0);
    HUD_Update__Fv();
    PROFILER_EndBlock__FPCc(D_FE_00114BC8);
    PROFILER_BeginBlock__FPCcUi(D_FE_00114BD8, 0);
    if (g_update_listener_override)
        SOUND_Update__FPC7MATRIX4T0(&g_update_listener_overrideMat, &g_update_listener_overrideMat);
    else
        SOUND_Update__FPC7MATRIX4T0(&g_cam_worldMat, &g_cam_worldMat);
    PROFILER_EndBlock__FPCc(D_FE_00114BD8);
    UPDATE_UpdateNoLcdDimming__Fv();
    CAMERA_CommitToDisplay__Fv();
    if (D_FE_000F04C8 == 0 || --D_FE_000F04C8 == 0) {
        if (D_FE_000F04CC != 0) {
            D_FE_000F04C8 = 0;
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(5, 0);
        }
    }
    PROFILER_EndBlock__FPCc(D_FE_00114BB0);
}
