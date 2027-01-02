/* func_FE_03C460 -- 848 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the systems of the front end: global variables, render targets, level
 * definitions, draw object and memory card managers, sound, HUD and texts, then
 * enters the front end's game mode.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/func_L05_023E30.c.
 */

typedef struct { unsigned char c[4]; } APERGBA;

typedef struct AglView {
    char pad_00[0x10];
    APERGBA color;                          /* 0x10 */
} AglView;

typedef struct AglRenderTargetBase {
    char pad_00[0xC];
    const void *vtbl;                       /* 0x0C */
    char name[0x20];                        /* 0x10 */
    char pad_30[0xB0];
    AglView *view;                          /* 0xE0 */
} AglRenderTargetBase;

typedef struct AglRenderTarget {
    AglRenderTargetBase base;               /* 0x00 */
    char pad_E4[0x11C];
} AglRenderTarget;

typedef struct tGLOBALVARS_ALL {
    int words[1];
} tGLOBALVARS_ALL;

typedef struct McpGlobals {
    char pad_00[0x18];
    int state;                              /* 0x18 */
    char pad_1C[0x14];
    unsigned int flags;                     /* 0x30 */
    char pad_34[4];
    unsigned long long platformFlags;       /* 0x38 */
    char pad_40[0x3A0];
    tGLOBALVARS_ALL globalVars;             /* 0x3E0 */
    char pad_3E4[0x1BADC];
    char memCardCommand[0x1D0];             /* 0x1BEC0 */
    unsigned char started;                  /* 0x1C090 */
    AglRenderTargetBase *mainTarget;        /* 0x1C094 */
    AglRenderTargetBase *hudTarget;         /* 0x1C098 */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;
extern McpGlobalsRef g_pMcpGlobals;

typedef struct ApeWorld ApeWorld;
typedef struct DrawObjManager { char bytes[0x2CB40]; } DrawObjManager;
typedef struct DrawObjManagerRef { DrawObjManager *instance; } DrawObjManagerRef;
extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
typedef struct MemCardManager { char bytes[0x740]; } MemCardManager;
typedef struct MemCardManagerRef { MemCardManager *instance; } MemCardManagerRef;
extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

extern unsigned char _11ApeProfiler$s_profiling;
extern const char _vt$15AglRenderTarget[];
extern ApeWorld *D_FE_00105330;
extern char SFX_hud_data[];
extern const char D_FE_00120938[];
extern const char D_FE_00120950[];
extern const char D_FE_00120968[];
extern const char D_FE_00120978[];
extern const char D_FE_00120990[];
extern const char D_FE_001209A0[];
extern const char D_FE_001209B0[];
extern void GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(tGLOBALVARS_ALL *globals, int keepOptions);
extern void MEMCARDCLIENT_SetCommandPtr__FP12tMEMCARD_CMD(void *command);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern AglRenderTargetBase *__19AglRenderTargetBase20AglRenderTargetEType(AglRenderTargetBase *self, int type);
extern char *StrncpyTerm__9ApeStringPcPCci(char *to, const char *from, int size);
extern void SetProjectionType__19AglRenderTargetBase24AglRenderTargetEProjType(AglRenderTargetBase *self, int type);
extern void Set__7ApeRGBAUcUcUcUc(APERGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern void Begin__11ApeProfilerPCc(const char *name);
extern void End__11ApeProfiler(void);
extern void Initialize__11ApeLevelDef(void);
extern DrawObjManager *__14DrawObjManager(DrawObjManager *self);
extern ApeWorld *BeginLoad__8ApeWorldUi(unsigned int slot);
extern void OnLevelStartUpLoad__14DrawObjManagerP8ApeWorld(DrawObjManager *self, ApeWorld *world);
extern void EndLoad__8ApeWorld(ApeWorld *self);
extern MemCardManager *__14MemCardManager(MemCardManager *self);
extern void MemCardMgrInitial__14MemCardManager(MemCardManager *self);
extern int GLOBALWAD_Load__Fv(void);
extern void MCPI_WaitForRcpGo__Fv(void);
extern void SYSTEM_InitializePart1__Fv(void);
extern void EngineConfig_InitMenu__Fv(void);
extern void UMD_Init__Fv(void);
extern void CONTROLLER_Init__Fv(void);
extern void SOUND_Init__Fv(void);
extern void SNDSTREAM_Init__Fv(void);
extern void HUDSOUND_Init__Fv(void);
extern void HUD_LoadHud__Fv(void);
extern void GAMELOCDBASE_ReloadLocDatabase__Fv(void);
extern void SYSTEM_InitializePart3__Fv(void);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void LOADER_RegisterTextureSetCB__Fv(void);
extern void SYSTEM_InitializePart2__FUi(unsigned int size);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern int SOUND_LoadBank__FPvT0PCcUi(void *data, void *buffer, const char *file, unsigned int id);
extern void HUD_Init__FP4VEC4(void *view);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int argument);

static __inline__ unsigned char IsProfiling(void)
{
    return _11ApeProfiler$s_profiling;
}

static __inline__ void *New(unsigned int size)
{
    return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10);
}

static __inline__ AglRenderTarget *ConstructRenderTarget(AglRenderTarget *target, int type)
{
    __19AglRenderTargetBase20AglRenderTargetEType(&target->base, type);
    target->base.vtbl = _vt$15AglRenderTarget;
    return target;
}

void func_FE_03C460(void)
{
    AglRenderTarget *scene;
    AglRenderTarget *overlays;
    APERGBA black;

    GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(&g_pMcpGlobals.instance->globalVars, 1);
    MEMCARDCLIENT_SetCommandPtr__FP12tMEMCARD_CMD(g_pMcpGlobals.instance->memCardCommand);
    g_pMcpGlobals.instance->mainTarget = (scene = (AglRenderTarget *)New(sizeof(AglRenderTarget)), &ConstructRenderTarget(scene, 0)->base);
    g_pMcpGlobals.instance->hudTarget = (overlays = (AglRenderTarget *)New(sizeof(AglRenderTarget)), &ConstructRenderTarget(overlays, 2)->base);
    StrncpyTerm__9ApeStringPcPCci(g_pMcpGlobals.instance->hudTarget->name, D_FE_00120938, sizeof(g_pMcpGlobals.instance->hudTarget->name));
    SetProjectionType__19AglRenderTargetBase24AglRenderTargetEProjType(g_pMcpGlobals.instance->hudTarget, 0);
    Set__7ApeRGBAUcUcUcUc(&black, 0, 0, 0, 0xFF);
    g_pMcpGlobals.instance->hudTarget->view->color = black;
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00120950);
    }
    Initialize__11ApeLevelDef();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    LOADER_RegisterTextureSetCB__Fv();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00120968);
    }
    __14DrawObjManager((DrawObjManager *)New(sizeof(DrawObjManager)));
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    D_FE_00105330 = BeginLoad__8ApeWorldUi(1);
    OnLevelStartUpLoad__14DrawObjManagerP8ApeWorld(_14DrawObjManager$s_singletonInstance.instance, D_FE_00105330);
    EndLoad__8ApeWorld(D_FE_00105330);
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00120978);
    }
    __14MemCardManager((MemCardManager *)New(sizeof(MemCardManager)));
    MemCardMgrInitial__14MemCardManager(_14MemCardManager$s_singletonInstance.instance);
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    g_pMcpGlobals.instance->flags |= 0x100;
    g_pMcpGlobals.instance->platformFlags |= 1LL << 38;
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00120990);
    }
    GLOBALWAD_Load__Fv();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    GlobalWad_ResetLoadedFlags__Fv();
    g_pMcpGlobals.instance->state = 2;
    MCPI_WaitForRcpGo__Fv();
    SYSTEM_InitializePart1__Fv();
    SYSTEM_InitializePart2__FUi(0x80000);
    EngineConfig_InitMenu__Fv();
    UMD_Init__Fv();
    CONTROLLER_Init__Fv();
    SOUND_Init__Fv();
    SNDSTREAM_Init__Fv();
    SOUND_LoadBank__FPvT0PCcUi(SFX_hud_data, 0, D_FE_001209A0, SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_001209B0));
    HUDSOUND_Init__Fv();
    HUD_LoadHud__Fv();
    HUD_Init__FP4VEC4(0);
    GAMELOCDBASE_ReloadLocDatabase__Fv();
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(0x10, 0);
    g_pMcpGlobals.instance->started = 1;
    SYSTEM_InitializePart3__Fv();
}
