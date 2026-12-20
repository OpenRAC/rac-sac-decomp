/* WEAPONLEVELUP_Update__Fv -- 944 bytes. LEVEL1.REL 0x03AC68 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x28; 12 of 236 words differ.
 * Several things differ. The prologue saves the float register and a saved
 * integer register in a different order, and the scene object address is
 * referenced through its extern symbol where retail uses a local reference
 * to a different address. Later, the byte store of the transformed-gadget
 * result sits before the third argument move rather than in the call delay
 * slot, and the table-index temporaries land in different registers while
 * the multiplies keep their order. Mixed class: relocation and symbol
 * naming, scheduling, and register allocation.
 *
 * Per-frame update of the weapon level-up scene. It advances the scene time
 * and counter, starts the effect when the counter is reached, tears the
 * scene down and returns to the game mode when the time expires, and
 * otherwise updates the bolt effects, sound, display setup and particles.
 *
 * Reopen once the real symbol for the level-up scene object is identified,
 * since the extern used here resolves to a different address than retail
 * and perturbs the base-register setup; then retry the store/argument
 * ordering by restructuring the table lookup into a pointer to the row.
 */
typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct Ape {
    char pad_00[4];
    float dt; /* 0x04 */
} Ape;

typedef struct LevelUp {
    char pad_00[0x8C];
    float f8C;            /* 0x8C */
    unsigned short m90[1]; /* 0x90 */
    char pad_92[0x4A];
    unsigned int gadget;  /* 0xDC */
    unsigned int e0;      /* 0xE0 */
    unsigned int count;   /* 0xE4 */
    char started;         /* 0xE8 */
    char pad_E9[0xB];
    float time;           /* 0xF4 */
} LevelUp;

typedef struct Scene {
    char pad_00[0xA0];
    char b_A0;
} Scene;

typedef struct Tbl {
    char pad_00[8];
    float f8;
    char pad_0C[8];
} Tbl;

extern LevelUp D_L01_0031B6C0;
extern Scene D_L01_0031B708;
extern Line_Group g_levelupData[];
extern MATRIX4 g_identityMatrix;
extern MATRIX4 g_saveCamMtx;
extern char *g_pMcpGlobals;
extern void *g_pActivePlayer;
extern unsigned char D_L01_00254108;
extern unsigned char D_L01_00254109;
extern unsigned int D_L01_00254104;
extern char D_L01_00254120[];
extern float D_L01_0025412C;
extern float D_L01_002944B0;
extern char D_L01_00294130[];

extern void MATERIAL_Update__Ff(float);
extern void DRAW_BeginUpdate__Fv(void);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int);
extern Ape *Inst__3Ape(void);
extern void func_L01_03C900(unsigned int, char *, float *);
extern void GU_UpdateWeaponInfo__FP6PLAYERUi(void *, unsigned int);
extern void SOUND_PauseAll__Fb(int);
extern void SNDSTREAM_Pause__Fb(int);
extern void Line_Stop__FP10Line_Group(Line_Group *);
extern void EngineConfig_EnableRenderStaticMeshes__Fb(int);
extern void func_L01_03CE40(void);
extern void SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(void *, MATRIX4 *);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int, int);
extern int GADGET_IsTransformed__FUi(unsigned int);
extern void WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi(LevelUp *, unsigned int, unsigned int);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *, unsigned int, int);
extern void func_L01_03B018(int, unsigned int, int);
extern int LevelUpBolt_RespawnMe__FP10Line_Group(Line_Group *);
extern void WEAPONLEVELUP_UpdateMoby__Fv(void);
extern void PAR_UpdateOnly__F10DRAW_LayerT0(int, int);
extern void DRAW_EndUpdate__Fv(void);
extern void SOUND_Update__FPC7MATRIX4T0(void *, void *);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(MATRIX4 *);
extern float DISPLAY_CalcFovX__Ff(float);
extern void DISPLAY_SetupProjection__Fffff(float, float, float, float);
extern void DISPLAY_CommitView__Fv(void);
extern void DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(MATRIX4 *, MATRIX4 *, MATRIX4 *, void *);
extern void DISPLAY_SetVisibilityPlanes__FP10ClipPlanes(void *);
extern void CHEAT_GetClipMatrix__FP7MATRIX4T0(MATRIX4 *, MATRIX4 *);
extern void DRAW_ApplyDisplay__FPC7MATRIX4N20(MATRIX4 *, MATRIX4 *, MATRIX4 *);
extern void PAR_UpdateAndTesselate__F10DRAW_LayerT0b(int, int, int);
extern void DRAW_PostUpdate__Fv(void);

void WEAPONLEVELUP_Update__Fv(void)
{
    MATRIX4 clip[2];
    unsigned int level;
    unsigned int lower;
    Line_Group *line;
    unsigned int i;
    unsigned int j;
    float v;
    float scale;

    MATERIAL_Update__Ff(1.0f / 30.0f);
    DRAW_BeginUpdate__Fv();
    level = GADGET_GetCurrentPowerLevel__FUi(D_L01_0031B6C0.gadget);
    D_L01_0031B6C0.time += Inst__3Ape()->dt;
    D_L01_0031B6C0.count++;
    if (D_L01_00254108 == 0) {
        if ((float)D_L01_0031B6C0.count >= 40.0f - D_L01_002944B0) {
            func_L01_03C900(D_L01_00254104, D_L01_00254120, &D_L01_002944B0);
            D_L01_00254108 = 1;
        }
    }
    if (D_L01_0025412C < D_L01_0031B6C0.time) {
        GU_UpdateWeaponInfo__FP6PLAYERUi(g_pActivePlayer, D_L01_0031B6C0.gadget);
        D_L01_0031B6C0.count = 0;
        D_L01_0031B6C0.started = 1;
        SOUND_PauseAll__Fb(0);
        SNDSTREAM_Pause__Fb(0);
        line = g_levelupData;
        do {
            Line_Stop__FP10Line_Group(line);
            line++;
        } while (line < g_levelupData + 32);
        EngineConfig_EnableRenderStaticMeshes__Fb(1);
        func_L01_03CE40();
        SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(*(void **)(g_pMcpGlobals + 0x1C094), &g_saveCamMtx);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        return;
    }
    if (D_L01_0031B6C0.count == 40) {
        D_L01_00254109 = GADGET_IsTransformed__FUi(D_L01_0031B6C0.gadget);
        WEAPONLEVELUP_InitMoby__FP13LevelUpWeaponUiUi(&D_L01_0031B6C0, D_L01_0031B6C0.gadget, level);
        WEAPON_GetGroupMask__FRUsUii(D_L01_0031B6C0.m90, D_L01_0031B6C0.gadget, -1);
        v = ((Tbl *)(D_L01_00294130 + (D_L01_00254109 * 0x14 + D_L01_0031B6C0.e0 * 0x28)))->f8;
        scale = 1.0f;
        if (v != 0.0f) {
            scale = v;
        }
        D_L01_0031B6C0.f8C = scale;
        for (i = 0; i < 16; i++) {
            func_L01_03B018(i, level, 1);
        }
    } else {
        lower = level - (D_L01_0031B6C0.count < 40);
        for (j = 0; j < 16; j++) {
            if (LevelUpBolt_RespawnMe__FP10Line_Group(&g_levelupData[j])) {
                func_L01_03B018(j, lower, 1);
            }
        }
    }
    WEAPONLEVELUP_UpdateMoby__Fv();
    PAR_UpdateOnly__F10DRAW_LayerT0(30, 31);
    DRAW_EndUpdate__Fv();
    SOUND_Update__FPC7MATRIX4T0(&D_L01_0031B708, &D_L01_0031B708);
    UPDATE_UpdateNoLcdDimming__Fv();
    DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(&g_identityMatrix);
    DISPLAY_SetupProjection__Fffff(DISPLAY_CalcFovX__Ff(0.54977876f), 0.54977876f, 1.0f, 10000.0f);
    DISPLAY_CommitView__Fv();
    DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(0, 0, 0, 0);
    DISPLAY_SetVisibilityPlanes__FP10ClipPlanes(0);
    CHEAT_GetClipMatrix__FP7MATRIX4T0(&clip[0], &clip[1]);
    DRAW_ApplyDisplay__FPC7MATRIX4N20(&g_identityMatrix, &clip[0], &clip[1]);
    PAR_UpdateAndTesselate__F10DRAW_LayerT0b(30, 31, 0);
    DRAW_PostUpdate__Fv();
    D_L01_0031B708.b_A0 = 0;
}
