/* WEAPONLEVELUP_Update__Fv -- 944 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of the weapon level-up screen: swaps in the new weapon
 * model after 40 frames, runs the bolts around it and draws the scene, and
 * returns to the game once the screen has been up long enough.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct LevelUpWeapon {
    char pad_00[0x48];
    MATRIX4 matrix;                         /* 0x48 */
    char pad_88[4];
    float scale;                            /* 0x8C */
    unsigned short groupMask;               /* 0x90 */
    char pad_92[0x4A];
    unsigned int gadget;                    /* 0xDC */
    int weapon;                             /* 0xE0 */
    unsigned int frames;                    /* 0xE4 */
    unsigned char finished;                 /* 0xE8 */
    char pad_E9[0xB];
    float time;                             /* 0xF4 */
} LevelUpWeapon;

typedef struct LevelUpPose {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float scale;                            /* 0x08 */
    float height;                           /* 0x0C */
    unsigned char turned;                   /* 0x10 */
} LevelUpPose;

extern LevelUpWeapon D_L01_0031B6C0;
extern LevelUpPose D_L01_00294130[][2];
extern unsigned char D_L01_00254109;
extern const MATRIX4 g_identityMatrix;
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);

typedef struct Line_Group { char bytes[0x60]; } Line_Group;
typedef struct ClipPlanes ClipPlanes;
typedef struct PLAYER PLAYER;
typedef struct AglTarget AglTarget;

typedef struct ApeTime {
    float unk_00;
    float delta;                            /* 0x04 */
} ApeTime;

typedef struct BurstParams {
    float lifetime;                         /* 0x00 */
    float unk_04;
    float size[3];                          /* 0x08 */
    unsigned int color[3];                  /* 0x14 */
} BurstParams;

typedef struct McpGlobals {
    char pad_00000[0x1C094];
    AglTarget *mainTarget;                  /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern PLAYER *g_pActivePlayer;
extern Line_Group g_levelupData[32];
extern MATRIX4 g_saveCamMtx;
extern int D_L01_00254104;
extern unsigned char D_L01_00254108;
extern float D_L01_00254120[3];
extern float D_L01_0025412C;
extern BurstParams D_L01_002944B0;

extern void MATERIAL_Update__Ff(float time);
extern void DRAW_BeginUpdate__Fv(void);
extern void DRAW_EndUpdate__Fv(void);
extern void DRAW_PostUpdate__Fv(void);
extern void DRAW_ApplyDisplay__FPC7MATRIX4N20(const MATRIX4 *view, const MATRIX4 *a, const MATRIX4 *b);
extern ApeTime *Inst__3Ape(void);
extern void func_L01_03C900(int handle, float *pos, BurstParams *params);
extern void func_L01_03B018(unsigned int index, unsigned int level, int arg2);
extern void func_L01_03CE40(void);
extern void GU_UpdateWeaponInfo__FP6PLAYERUi(PLAYER *player, unsigned int gadget);
extern void SOUND_PauseAll__Fb(unsigned char pause);
extern void SNDSTREAM_Pause__Fb(int pause);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void Line_Stop__FP10Line_Group(Line_Group *line);
extern int LevelUpBolt_RespawnMe__FP10Line_Group(Line_Group *line);
extern void EngineConfig_EnableRenderStaticMeshes__Fb(unsigned char enable);
extern void SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(AglTarget *self, const MATRIX4 *matrix);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern int WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi(LevelUpWeapon *weapon, unsigned int gadget, unsigned int level);
extern void WEAPONLEVELUP_UpdateMoby__Fv(void);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void PAR_UpdateOnly__F10DRAW_LayerT0(int first, int last);
extern void PAR_UpdateAndTesselate__F10DRAW_LayerT0b(int first, int last, unsigned char paused);
extern void DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(const MATRIX4 *camera);
extern float DISPLAY_CalcFovX__Ff(float fovY);
extern void DISPLAY_SetupProjection__Fffff(float fovX, float fovY, float nearPlane, float farPlane);
extern void DISPLAY_CommitView__Fv(void);
extern void DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(MATRIX4 *world, MATRIX4 *view, MATRIX4 *projection, ClipPlanes *planes);
extern void DISPLAY_SetVisibilityPlanes__FP10ClipPlanes(ClipPlanes *planes);
extern void CHEAT_GetClipMatrix__FP7MATRIX4T0(MATRIX4 *clip, MATRIX4 *inverse);

void WEAPONLEVELUP_Update__Fv(void)
{
    MATRIX4 clip;
    MATRIX4 inverse;
    unsigned int level;
    unsigned int i;

    MATERIAL_Update__Ff(1.0f / 25.0f);
    DRAW_BeginUpdate__Fv();
    level = GADGET_GetCurrentPowerLevel__FUi(D_L01_0031B6C0.gadget);
    D_L01_0031B6C0.time += Inst__3Ape()->delta;
    D_L01_0031B6C0.frames++;
    if (!D_L01_00254108 && D_L01_0031B6C0.frames >= 40.0f - D_L01_002944B0.lifetime) {
        func_L01_03C900(D_L01_00254104, D_L01_00254120, &D_L01_002944B0);
        D_L01_00254108 = 1;
    }
    if (D_L01_0031B6C0.time > D_L01_0025412C) {
        GU_UpdateWeaponInfo__FP6PLAYERUi(g_pActivePlayer, D_L01_0031B6C0.gadget);
        D_L01_0031B6C0.frames = 0;
        D_L01_0031B6C0.finished = 1;
        SOUND_PauseAll__Fb(0);
        SNDSTREAM_Pause__Fb(0);
        for (i = 0; i < 32; i++) {
            Line_Stop__FP10Line_Group(&g_levelupData[i]);
        }
        EngineConfig_EnableRenderStaticMeshes__Fb(1);
        func_L01_03CE40();
        SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(g_pMcpGlobals.instance->mainTarget, &g_saveCamMtx);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        return;
    }
    if (D_L01_0031B6C0.frames == 40) {
        float poseScale;
        float scale;

        D_L01_00254109 = GADGET_IsTransformed__FUi(D_L01_0031B6C0.gadget);
        WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi(&D_L01_0031B6C0, D_L01_0031B6C0.gadget, level);
        WEAPON_GetGroupMask__FRUsUii(&D_L01_0031B6C0.groupMask, D_L01_0031B6C0.gadget, -1);
        poseScale = D_L01_00294130[D_L01_0031B6C0.weapon][D_L01_00254109].scale;
        scale = 1.0f;
        if (poseScale != 0.0f) {
            scale = poseScale;
        }
        D_L01_0031B6C0.scale = scale;
        for (i = 0; i < 16; i++) {
            func_L01_03B018(i, level, 1);
        }
    } else {
        unsigned int shown = level - (D_L01_0031B6C0.frames < 40);

        for (i = 0; i < 16; i++) {
            if (LevelUpBolt_RespawnMe__FP10Line_Group(&g_levelupData[i])) {
                func_L01_03B018(i, shown, 1);
            }
        }
    }
    WEAPONLEVELUP_UpdateMoby__Fv();
    PAR_UpdateOnly__F10DRAW_LayerT0(30, 31);
    DRAW_EndUpdate__Fv();
    SOUND_Update__FPC7MATRIX4T0(&D_L01_0031B6C0.matrix, &D_L01_0031B6C0.matrix);
    UPDATE_UpdateNoLcdDimming__Fv();
    DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(&g_identityMatrix);
    DISPLAY_SetupProjection__Fffff(DISPLAY_CalcFovX__Ff(0.54977876f), 0.54977876f, 1.0f, 10000.0f);
    DISPLAY_CommitView__Fv();
    DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(0, 0, 0, 0);
    DISPLAY_SetVisibilityPlanes__FP10ClipPlanes(0);
    CHEAT_GetClipMatrix__FP7MATRIX4T0(&clip, &inverse);
    DRAW_ApplyDisplay__FPC7MATRIX4N20(&g_identityMatrix, &clip, &inverse);
    PAR_UpdateAndTesselate__F10DRAW_LayerT0b(30, 31, 0);
    DRAW_PostUpdate__Fv();
    D_L01_0031B6C0.finished = 0;
}
