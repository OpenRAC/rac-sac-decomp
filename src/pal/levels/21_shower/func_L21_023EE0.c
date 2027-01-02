/* func_L21_023EE0 -- 4544 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the game systems of a level module and loads its level.
 *
 * Creates the two render targets (the scene and its overlays), initialises the
 * animation, level definition, drawing, memory card and sound systems, loads the
 * global and level archives, then the level named by the current level number and
 * the hero skin.  Each level has its own set of animation cursor pools.  Every
 * phase is timed when profiling is on.  Returns 0 when one of the archives could
 * not be loaded.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;
struct AglTexture;

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[4];
    int id;                                 /* 0x14 */
    char pad_18[0x18];
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawVert {
    AVec3 pos;                              /* 0x00 */
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    short nVerts;                           /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct BinMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    void *data;                             /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
} BinMap;

typedef struct Scissor {
    unsigned short x, y, w, h;
} Scissor;

typedef struct StreamTxt {
    int id;                                 /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
} StreamTxt;

typedef struct StreamTable {
    const char **names;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
} StreamTable;

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x200];
    DrawObj obj2D[0x320];
    AMtx mtx[0x200];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1400];
    int nVert;                              /* +0x00 */
    AglTexture *defMaterial;                /* +0x04 */
    AglTexture *material2D;                 /* +0x08 */
    void *m0C;
    void *m10;
    void *m14;
    void *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    void *m24;
    void *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    int fontTex[0xD7];                         /* +0x58 */
    AglTexture *mapHidden;                  /* +0x60 */
    AglTexture *mapReveal;                  /* +0x64 */
    unsigned char levelLoaded;              /* +0x68 */
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;                      /* +0x83 */
    unsigned char useHackColor;             /* +0x87 */
    unsigned char useHackMaterial;          /* +0x88 */
    unsigned char hackLayer;                /* +0x89 */
    unsigned char useHackLayer;             /* +0x8A */
    unsigned char vignette;                 /* +0x8B */
    Scissor scissor[8];                     /* +0x8C */
    unsigned char scissorOn;                /* +0xCC */
    unsigned char nScissor;                 /* +0xCD */
    unsigned short nScissored;              /* +0xCE */
    StreamTxt stream[2];                    /* +0xD0 */
    StreamTable streamTable[2];             /* +0xE0 */
    int wF0;
    AglTexture *hackInst[4];        /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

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
    char pad_E4[0x11C];
} AglRenderTargetBase;

typedef struct AglRenderTarget {
    AglRenderTargetBase base;               /* 0x000 */
} AglRenderTarget;

typedef struct ApeLevelInst {
    int w00, w04, w08;
} ApeLevelInst;

typedef struct McpGlobals {
    int w00;
    int command;                            /* 0x04 */
    int levelId;                            /* 0x08 */
    char pad_0C[0xC];
    int state;                              /* 0x18 */
    char pad_1C[0x14];
    unsigned int flags;                     /* 0x30 */
    char pad_34[0x38];
    int w6C;                                /* 0x6C */
    unsigned char b70;                      /* 0x70 */
    char pad_71[0x1BE4F];
    char memCardCommand[0x140];             /* 0x1BEC0 */
    char streamerCommand[0x94];             /* 0x1C000 */
    AglRenderTargetBase *mainTarget;        /* 0x1C094 */
    AglRenderTargetBase *hudTarget;         /* 0x1C098 */
    ApeLevelInst *level;                    /* 0x1C09C */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;
extern McpGlobalsRef g_pMcpGlobals;

typedef struct GlobalVars {
    char pad_00[0x18];
    int wideScreen;                         /* 0x18 */
} GlobalVars;

typedef struct GlobalVarsRef { GlobalVars *instance; } GlobalVarsRef;
extern GlobalVarsRef pGV;
typedef struct MemCardManager { char bytes[0x740]; } MemCardManager;
typedef struct MemCardManagerRef { MemCardManager *instance; } MemCardManagerRef;
extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
typedef struct ApeLevelDef ApeLevelDef;

/* Sorted map from the hash of a name to a level definition, with the last index found. */
typedef struct LevelDefEntry {
    unsigned int key;                       /* 0x00 */
    ApeLevelDef *value;                     /* 0x04 */
} LevelDefEntry;

typedef struct LevelDefMap {
    char pad_00[0x10];
    LevelDefEntry *items;                   /* 0x10 */
    int flags;                              /* 0x14 */
    int f18;                                /* 0x18 */
    int current;                            /* 0x1C */
} LevelDefMap;

extern LevelDefMap _11ApeLevelDef$s_levelDef;

typedef struct CursorPoolConfig {
    int first;                              /* 0x00 */
    int second;                             /* 0x04 */
} CursorPoolConfig;

typedef struct { CursorPoolConfig pool[1]; } CursorPools1;
typedef struct { CursorPoolConfig pool[2]; } CursorPools2;
typedef struct { CursorPoolConfig pool[3]; } CursorPools3;
typedef struct { CursorPoolConfig pool[4]; } CursorPools4;
typedef struct { CursorPoolConfig pool[5]; } CursorPools5;
typedef struct { CursorPoolConfig pool[6]; } CursorPools6;
typedef struct { CursorPoolConfig pool[7]; } CursorPools7;
typedef struct { CursorPoolConfig pool[8]; } CursorPools8;
extern const CursorPools1 D_L21_002B38A8;
extern const CursorPools6 D_L21_002B34F0;
extern const CursorPools3 D_L21_002B3520;
extern const CursorPools4 D_L21_002B38B0;
extern const CursorPools6 D_L21_002B3538;
extern const CursorPools5 D_L21_002B3568;
extern const CursorPools7 D_L21_002B3590;
extern const CursorPools6 D_L21_002B35C8;
extern const CursorPools6 D_L21_002B35F8;
extern const CursorPools7 D_L21_002B3628;
extern const CursorPools7 D_L21_002B3660;
extern const CursorPools5 D_L21_002B3698;
extern const CursorPools5 D_L21_002B36C0;
extern const CursorPools4 D_L21_002B36E8;
extern const CursorPools5 D_L21_002B3708;
extern const CursorPools6 D_L21_002B3730;
extern const CursorPools2 D_L21_002B3760;
extern const CursorPools7 D_L21_002B3770;
extern const CursorPools6 D_L21_002B37A8;
extern const CursorPools3 D_L21_002B37D8;
extern const CursorPools5 D_L21_002B37F0;
extern const CursorPools8 D_L21_002B3818;
extern const CursorPools2 D_L21_002B3858;
extern const CursorPools6 D_L21_002B3868;
extern const CursorPools2 D_L21_002B3898;
extern unsigned char _11ApeProfiler$s_profiling;
extern const char _vt$15AglRenderTarget[];
typedef struct LevelIdVar { int value; } LevelIdVar;
extern LevelIdVar G_levelId;
extern char G_wadFilename[];
extern const char *g_main_LevelName[];

/* The level asked for by the launcher and the definition of the level being loaded. */
extern int D_L21_0026F48C;

extern ApeLevelDef *D_L21_0026F3FC;
extern const char D_L21_002B3400[];
extern const char D_L21_002B3408[];
extern const char D_L21_002B3420[];
extern const char D_L21_002B3438[];
extern const char D_L21_002B3450[];
extern const char D_L21_002B3458[];
extern const char D_L21_002B3470[];
extern const char D_L21_002B3488[];
extern const char D_L21_002B3498[];
extern const char D_L21_002B34A8[];
extern const char D_L21_002B34B8[];
extern const char D_L21_002B34D0[];
extern const char D_L21_002B34E0[];
extern const char D_L21_002B38D0[];
extern void Begin__11ApeProfilerPCc(const char *name);
extern void End__11ApeProfiler(void);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern AglRenderTargetBase *__19AglRenderTargetBase20AglRenderTargetEType(AglRenderTargetBase *self, int type);
extern void SetAspectRatio__19AglRenderTargetBasef(AglRenderTargetBase *self, float ratio);
extern void SetAspectRatio__3Aglf(float ratio);
extern void SetProjectionType__19AglRenderTargetBase24AglRenderTargetEProjType(AglRenderTargetBase *self, int type);
extern char *StrncpyTerm__9ApeStringPcPCci(char *to, const char *from, int size);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(LevelDefMap *map, const unsigned int *key, int *index);
extern void Set__7ApeRGBAUcUcUcUc(APERGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern DrawObjManager *__14DrawObjManager(DrawObjManager *self);
extern void OnLevelLoad__14DrawObjManager(DrawObjManager *self);
extern MemCardManager *__14MemCardManager(MemCardManager *self);
extern void MemCardMgrInitial__14MemCardManager(MemCardManager *self);
extern void BeginLoad__12ApeLevelInst(ApeLevelInst *self);
extern void Load__12ApeLevelInstP11ApeLevelDefP15AglRenderTarget(ApeLevelInst *self, ApeLevelDef *def, AglRenderTargetBase *target);
extern void EndLoad__12ApeLevelInst(ApeLevelInst *self);
extern void MEMCARDCLIENT_SetCommandPtr__FP12tMEMCARD_CMD(void *command);
extern void BACKGSTREAMER_CLIENT_SetCommandPtr__FP18tBACKGSTREAMER_CMD(void *command);
extern void Initialize__12ApeAnimation(void);
extern void Initialize__11ApeLevelDef(void);
extern int LoadLevelsXML__11ApeLevelDefPCc(const char *path);
extern void LOADER_RegisterIgnoreDataCB__Fv(void);
extern void LOADER_RegisterTextureSetCB__Fv(void);
extern void LOADER_initMobyTableData__FUi(unsigned int level);
extern int LOADER_LoadLevelWAD__FPCcb(const char *path, int async);
extern void LOADER_LoadIgnoreData__FPCc(const char *level);
extern void LOADER_COLInit__FUi(unsigned int count);
extern void SYSTEM_InitializePart1__Fv(void);
extern void SYSTEM_InitializePart2__FUi(unsigned int size);
extern void SYSTEM_InitializePart3__Fv(void);
extern int GLOBALWAD_Load__Fv(void);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int LEVEL_GetHeroSkinToLoad__Fv(void);
extern void *HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb(int skin, int async);
extern void HEROSKIN_LoadSelectedSpecilaSkin__Fv(void);
extern void SOUND_Init__Fv(void);
extern void SNDSTREAM_Init__Fv(void);
extern void SACFogInitialize__Fv(void);
extern void MCPI_WaitForRcpGo__Fv(void);
extern void EngineConfig_InitMenu__Fv(void);
extern void CONTROLLER_Init__Fv(void);
extern void LEVEL_InitDifficulty__Fv(void);
extern void PLAYER_Init__Fv(void);
extern void TARGET_Init__Fv(void);
extern void CAMERA_Init__Fv(void);
extern void CAMDRIVER_Init__Fv(void);
extern void CAMDEBUG_Init__Fv(void);
extern void CAMSHAKE_Init__Fv(void);
extern void ANIM_Init__FPC21ANIM_CursorPoolConfigUi(const CursorPoolConfig *pools, unsigned int count);
extern void ALPHASORT_Init__Fv(void);
extern void DR_Init__Fv(void);
extern void MATERIAL_Init__Fv(void);
extern void LIGHT_Init__Fv(void);
extern void DEBUGDRAW_Init__Fv(void);
extern void FX_Init__Fv(void);
extern void LEVEL_Init__Fv(void);
extern void LEVEL_LoadLevel__FPCc(const char *path);
extern void LEVEL_PostLoadLevelInit__Fv(void);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void UPDATE_GameModeInit__Fv(void);
extern void ANIM_PostInit__Fv(void);
extern int VID_IsMovieEnabled__Fv(void);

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

static __inline__ ApeLevelInst *ConstructLevelInst(ApeLevelInst *level)
{
    level->w00 = 0;
    level->w04 = 0;
    level->w08 = 0;
    return level;
}

static __inline__ unsigned char SelectLevelDef(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ ApeLevelDef *GetLevelDef(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index == -1) {
        return 0;
    }
    map->current = index;
    return map->items[index].value;
}

static __inline__ ApeLevelDef *FindLevelDef(const char *name)
{
    unsigned int key = GenerateHash32__7ApeHashPCc(name);

    if (SelectLevelDef(&_11ApeLevelDef$s_levelDef, &key)) {
        return GetLevelDef(&_11ApeLevelDef$s_levelDef, &key);
    }
    return 0;
}

static __inline__ void InitCursorPools1(const CursorPools1 *config)
{
    CursorPools1 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 1);
}

static __inline__ void InitCursorPools2(const CursorPools2 *config)
{
    CursorPools2 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 2);
}

static __inline__ void InitCursorPools3(const CursorPools3 *config)
{
    CursorPools3 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 3);
}

static __inline__ void InitCursorPools4(const CursorPools4 *config)
{
    CursorPools4 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 4);
}

static __inline__ void InitCursorPools5(const CursorPools5 *config)
{
    CursorPools5 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 5);
}

static __inline__ void InitCursorPools6(const CursorPools6 *config)
{
    CursorPools6 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 6);
}

static __inline__ void InitCursorPools7(const CursorPools7 *config)
{
    CursorPools7 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 7);
}

static __inline__ void InitCursorPools8(const CursorPools8 *config)
{
    CursorPools8 pools = *config;

    ANIM_Init__FPC21ANIM_CursorPoolConfigUi(pools.pool, 8);
}

int func_L21_023EE0(void)
{
    int loaded;
    int skin;
    const char *path;
    AglRenderTarget *scene;
    AglRenderTarget *overlays;
    ApeLevelInst *level;

    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B3400);
    }
    MEMCARDCLIENT_SetCommandPtr__FP12tMEMCARD_CMD(g_pMcpGlobals.instance->memCardCommand);
    loaded = 1;
    g_pMcpGlobals.instance->mainTarget = (scene = (AglRenderTarget *)New(sizeof(AglRenderTarget)), &ConstructRenderTarget(scene, 0)->base);
    if (pGV.instance->wideScreen == 0) {
        SetAspectRatio__19AglRenderTargetBasef(g_pMcpGlobals.instance->mainTarget, 4.0f / 3.0f);
        SetAspectRatio__3Aglf(4.0f / 3.0f);
    }
    g_pMcpGlobals.instance->hudTarget = (overlays = (AglRenderTarget *)New(sizeof(AglRenderTarget)), &ConstructRenderTarget(overlays, 2)->base);
    StrncpyTerm__9ApeStringPcPCci(g_pMcpGlobals.instance->hudTarget->name, D_L21_002B3408, sizeof(g_pMcpGlobals.instance->hudTarget->name));
    SetProjectionType__19AglRenderTargetBase24AglRenderTargetEProjType(g_pMcpGlobals.instance->hudTarget, 0);
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B3420);
    }
    Initialize__12ApeAnimation();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B3438);
    }
    Initialize__11ApeLevelDef();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    LOADER_RegisterIgnoreDataCB__Fv();
    LOADER_RegisterTextureSetCB__Fv();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B3450);
    }
    path = D_L21_002B3458;
    if (D_L21_0026F48C <= 32) {
        path = Make__9ApeStringPCce(D_L21_002B3470, D_L21_0026F48C);
    }
    LoadLevelsXML__11ApeLevelDefPCc(path);
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B3488);
    }
    __14DrawObjManager((DrawObjManager *)New(sizeof(DrawObjManager)));
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B3498);
    }
    __14MemCardManager((MemCardManager *)New(sizeof(MemCardManager)));
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    g_pMcpGlobals.instance->flags |= 0x100;
    BACKGSTREAMER_CLIENT_SetCommandPtr__FP18tBACKGSTREAMER_CMD(g_pMcpGlobals.instance->streamerCommand);
    SYSTEM_InitializePart1__Fv();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B34A8);
    }
    if (!GLOBALWAD_Load__Fv()) {
        loaded = 0;
    }
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    LOADER_initMobyTableData__FUi(21);
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B34B8);
    }
    skin = LEVEL_GetHeroSkinToLoad__Fv();
    if (!LOADER_LoadLevelWAD__FPCcb(G_wadFilename, 0)) {
        loaded = 0;
    }
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B34D0);
    }
    SOUND_Init__Fv();
    SNDSTREAM_Init__Fv();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B34E0);
    }
    g_pMcpGlobals.instance->level = (level = (ApeLevelInst *)New(sizeof(ApeLevelInst)), ConstructLevelInst(level));
    D_L21_0026F3FC = FindLevelDef(g_main_LevelName[G_levelId.value]);
    if (D_L21_0026F3FC != 0) {
        BeginLoad__12ApeLevelInst(g_pMcpGlobals.instance->level);
        Load__12ApeLevelInstP11ApeLevelDefP15AglRenderTarget(g_pMcpGlobals.instance->level, D_L21_0026F3FC, g_pMcpGlobals.instance->mainTarget);
        HEROSKIN_BeginLoadSinglePlayerSkin__F12SPHeroSkinIdb(skin, 0);
        OnLevelLoad__14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance);
        MemCardMgrInitial__14MemCardManager(_14MemCardManager$s_singletonInstance.instance);
        EndLoad__12ApeLevelInst(g_pMcpGlobals.instance->level);
    }
    SACFogInitialize__Fv();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    LOADER_LoadIgnoreData__FPCc(g_main_LevelName[G_levelId.value]);
    GlobalWad_ResetLoadedFlags__Fv();
    g_pMcpGlobals.instance->w6C = 0;
    g_pMcpGlobals.instance->b70 = 0;
    g_pMcpGlobals.instance->levelId = G_levelId.value;
    g_pMcpGlobals.instance->state = 2;
    MCPI_WaitForRcpGo__Fv();
    SYSTEM_InitializePart2__FUi(0x80000);
    EngineConfig_InitMenu__Fv();
    CONTROLLER_Init__Fv();
    LEVEL_InitDifficulty__Fv();
    PLAYER_Init__Fv();
    TARGET_Init__Fv();
    CAMERA_Init__Fv();
    CAMDRIVER_Init__Fv();
    CAMDEBUG_Init__Fv();
    CAMSHAKE_Init__Fv();
    switch (G_levelId.value) {
    case 1:
        InitCursorPools6(&D_L21_002B34F0);
        break;
    case 2:
        InitCursorPools3(&D_L21_002B3520);
        break;
    case 4:
        InitCursorPools6(&D_L21_002B3538);
        break;
    case 5:
        InitCursorPools5(&D_L21_002B3568);
        break;
    case 7:
        InitCursorPools7(&D_L21_002B3590);
        break;
    case 8:
        InitCursorPools6(&D_L21_002B35C8);
        break;
    case 10:
        InitCursorPools6(&D_L21_002B35F8);
        break;
    case 11:
    case 12:
        InitCursorPools7(&D_L21_002B3628);
        break;
    case 13:
        InitCursorPools7(&D_L21_002B3660);
        break;
    case 15:
        InitCursorPools5(&D_L21_002B3698);
        break;
    case 16:
        InitCursorPools5(&D_L21_002B36C0);
        break;
    case 17:
        InitCursorPools4(&D_L21_002B36E8);
        break;
    case 18:
        InitCursorPools5(&D_L21_002B3708);
        break;
    case 19:
        InitCursorPools6(&D_L21_002B3730);
        break;
    case 20:
        InitCursorPools2(&D_L21_002B3760);
        break;
    case 22:
        InitCursorPools7(&D_L21_002B3770);
        break;
    case 23:
        InitCursorPools6(&D_L21_002B37A8);
        break;
    case 24:
    case 32:
        InitCursorPools3(&D_L21_002B37D8);
        break;
    case 26:
        InitCursorPools5(&D_L21_002B37F0);
        break;
    case 27:
        InitCursorPools8(&D_L21_002B3818);
        break;
    case 28:
        InitCursorPools2(&D_L21_002B3858);
        break;
    case 29:
        InitCursorPools6(&D_L21_002B3868);
        break;
    case 30:
        InitCursorPools2(&D_L21_002B3898);
        break;
    case 31:
        InitCursorPools1(&D_L21_002B38A8);
        break;
    case 3:
    case 9:
    case 14:
    case 21:
    case 25:
        InitCursorPools4(&D_L21_002B38B0);
        break;
    default:
        InitCursorPools1(&D_L21_002B38A8);
        break;
    }
    ALPHASORT_Init__Fv();
    DR_Init__Fv();
    MATERIAL_Init__Fv();
    LIGHT_Init__Fv();
    LOADER_COLInit__FUi(0x41);
    DEBUGDRAW_Init__Fv();
    FX_Init__Fv();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_L21_002B38D0);
    }
    LEVEL_Init__Fv();
    LEVEL_LoadLevel__FPCc(G_wadFilename);
    LEVEL_PostLoadLevelInit__Fv();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    UPDATE_GameModeInit__Fv();
    ANIM_PostInit__Fv();
    SYSTEM_InitializePart3__Fv();
    if (VID_IsMovieEnabled__Fv()) {
        APERGBA black;

        Set__7ApeRGBAUcUcUcUc(&black, 0, 0, 0, 0xFF);
        g_pMcpGlobals.instance->hudTarget->view->color = black;
    }
    HEROSKIN_LoadSelectedSpecilaSkin__Fv();
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
    return loaded;
}
