/* main_GameStart__Fi -- 1468 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Entry point of a level module: starts the engine, loads the level, runs the
 * game loop (update, 3D view, HUD, special view effects) as long as the launcher
 * asks for it, then unloads the level and requests the next one.
 * Adapted from rac-sac-decomp src/levels/shared/main_GameStart__Fi_L24.c.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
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

/* A packed vertex of an effects mesh, and a triangle of them. */
typedef struct FXVert {
    unsigned short u, v;                    /* 0x00: 1/2048 of the texture */
    unsigned short color;                   /* 0x04: 4 bits each of A, B, G, R */
    unsigned short pad_06[3];
    VEC3 pos;                               /* 0x0C */
} FXVert;

typedef struct FXTri {
    FXVert vert[3];                         /* 0x00 */
} FXTri;

/* One object of the effects pass: a list of vertices drawn back to front. */
typedef struct DrawObjFX {
    unsigned short count;                   /* 0x00 */
    FXTri *tris;                            /* 0x04 */
    int texture;                            /* 0x08 */
    int depth;                              /* 0x0C */
    unsigned short *order;                  /* 0x10 */
    AMtx *mtx;                              /* 0x14 */
} DrawObjFX;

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
    DrawVert vert[0x1800];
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
    /* The levels with the effects pass keep two frames of it. */
    DrawObjFX fx[2][16];                    /* 0x43918 */
    short nFX[2];                           /* 0x43C18 */
    char *fxStart[2];                       /* 0x43C1C */
    char *fxEnd[2];                         /* 0x43C24 */
    char *fxCur[2];                         /* 0x43C2C */
    char *extraStart;                       /* 0x43C34 */
    char *extraEnd;                         /* 0x43C38 */
    char *extraCur;                         /* 0x43C3C */
    signed char fxFrame;                    /* 0x43C40 */
    BinMap fxOrder;                         /* 0x43C44 */
    unsigned char fxHold;                   /* 0x43C60 */
    AglTexture *fxMaterial[2];              /* 0x43C64 */
    int fontTex[2];                         /* +0x3AC */
    AglTexture *mapHidden;                  /* +0x3B4 */
    AglTexture *mapReveal;                  /* +0x3B8 */
    unsigned char levelLoaded;              /* +0x3BC */
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;                      /* +0x3D7 */
    unsigned char useHackColor;             /* +0x3DB */
    unsigned char useHackMaterial;          /* +0x3DC */
    unsigned char hackLayer;                /* +0x3DD */
    unsigned char useHackLayer;             /* +0x3DE */
    unsigned char vignette;                 /* +0x3DF */
    Scissor scissor[8];                     /* +0x3E0 */
    unsigned char scissorOn;                /* +0x420 */
    unsigned char nScissor;                 /* +0x421 */
    unsigned short nScissored;              /* +0x422 */
    StreamTxt stream[2];                    /* +0x424 */
    StreamTable streamTable[2];             /* +0x434 */
    int wF0;
    AglTexture *hackInst[4];        /* +0x448 */
    int hackMode;                           /* +0x458 */
    unsigned char dropObjs;                 /* +0x45C */
    float dropRate;                         /* +0x460 */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

typedef struct MCEntry {
    unsigned char b0;
    int w4, w8, wC;
} MCEntry;

typedef struct MemCardManager {
    char card[2][0x10];                     /* 0x00 */
    unsigned char b20, b21;
    char pad_22[2];
    MCEntry entry[4];                       /* 0x24 */
    char pad_64[0x70];
    int fileId[3];                          /* 0xD4 */
    unsigned char bE0;
    char pad_E1[0x233];
    int w314;
    int w318;
    unsigned char b31C;
    char baseName[0x23];                    /* 0x31D */
    int w340;
    char pad_344[0x7C];
    int w3C0, w3C4;
    char pad_3C8[0x200];
    int w5C8;
    unsigned char b5CC, b5CD;
    char pad_5CE[0x102];
    unsigned char b6D0;
    AglTexture *background;                 /* 0x6D4 */
    AglTexture *panel;                      /* 0x6D8 */
    int gameMode;                           /* 0x6DC */
    int slot;                               /* 0x6E0 */
    int w6E4, w6E8, w6EC, w6F0;
    char states[0x24];                      /* 0x6F4 */
    int w718, w71C, w720;
    unsigned char b724, b725;
} MemCardManager;

typedef struct MemCardManagerRef { MemCardManager *instance; } MemCardManagerRef;
extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

typedef union PlatformFlags {
    struct {
        unsigned long low : 32;
        unsigned char f32 : 1;
        unsigned char f33 : 1;
        unsigned char f34 : 1;
        unsigned char f35 : 1;
        unsigned char f36 : 1;
        unsigned char f37 : 1;
        unsigned char f38 : 1;
        unsigned char f39 : 1;
    } bits;
    unsigned long all;
} PlatformFlags;

typedef struct PlatformGlobals {
    char pad_000[0x434];
    int displayMode;                        /* 0x434 */
    PlatformFlags flags;                    /* 0x438 */
    unsigned int mcpSize;                   /* 0x440 */
    unsigned int mcpCode;                   /* 0x444 */
    unsigned int mcpData;                   /* 0x448 */
    unsigned int used;                      /* 0x44C */
    unsigned int free;                      /* 0x450 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;

typedef struct AglTarget {
    char pad_00[0x54];
    unsigned char clear;                    /* 0x54 */
    char pad_55[0x8B];
    struct AglView *view;                   /* 0xE0 */
    char pad_E4[0x14];
    unsigned char **hackFlag;               /* 0xF8 */
} AglTarget;

typedef struct AglView {
    char pad_00[0x10];
    APERGBA color;                          /* 0x10 */
} AglView;

typedef struct McpState {
    int w00;
    int command;                            /* 0x04 */
    char pad_08[0x30];
    PlatformFlags flags;                    /* 0x38 */
    char pad_40[0x1C094 - 0x40];
    AglTarget *mainTarget;                  /* 0x1C094 */
    AglTarget *hudTarget;                   /* 0x1C098 */
    void *level;                            /* 0x1C09C */
} McpState;

typedef struct McpStateRef { McpState *instance; } McpStateRef;
extern McpStateRef g_pMcpGlobals;
static __inline__ unsigned char Mcp_f37(McpState *mcp) { return mcp->flags.bits.f37; }
static __inline__ unsigned char Mcp_f39(McpState *mcp) { return mcp->flags.bits.f39; }

static __inline__ void ClearMap(BinMap *map)
{
    map->count = 0;
}

/* The effects frame that is not being filled. */
static __inline__ int OtherFXFrame(const DrawObjManager *mgr)
{
    return mgr->fxFrame == 0;
}

/* Switches to the other effects frame and empties it. */
static __inline__ void BeginFXFrame(DrawObjManager *mgr)
{
    if (mgr->nFX[OtherFXFrame(mgr)] > 0 && mgr->fxHold < 255) {
        mgr->fxHold++;
    } else if (mgr->fxHold != 0) {
        mgr->fxHold--;
    }
    mgr->extraCur = mgr->extraStart;
    mgr->nFX[OtherFXFrame(mgr)] = 0;
    mgr->fxCur[OtherFXFrame(mgr)] = mgr->fxStart[OtherFXFrame(mgr)];
    if (mgr->fxFrame == 0) {
        mgr->fxFrame = 1;
    } else {
        mgr->fxFrame = 0;
    }
}

/* Prepares the draw object pools for a new frame. */
static __inline__ void BeginFrame(DrawObjManager *mgr)
{
    mgr->nVert = 0;
    mgr->nMesh = 0;
    mgr->n2D = 0;
    mgr->n3D = 0;
    mgr->nMtx = 1;
    ClearMap(&mgr->materials);
    mgr->meshCur = mgr->meshStart;
    mgr->meshTop = mgr->meshEnd;
    mgr->hackLayer = 30;
    mgr->useHackLayer = 0;
    mgr->vignette = 0;
    mgr->nScissor = 0;
    mgr->nScissored = 0;
    mgr->scissorOn = 0;
    BeginFXFrame(mgr);
    mgr->wF0 = 0;
    mgr->dropObjs = 0;
}

typedef struct ThreadStatus {
    int words[12];
} ThreadStatus;

typedef struct GameMode {
    unsigned int mode;
    unsigned int previous;
    int argument;
} GameMode;

typedef struct ApeInst {
    int w00;
    float frameTime;                        /* 0x04 */
} ApeInst;

typedef struct SkyView {
    char pad_000[0x180];
    APERGBA color;                          /* 0x180 */
} SkyView;

typedef struct ByteVar { unsigned char value; } ByteVar;
extern int GetThreadId(void);
extern int ChangeThreadPriority(int thread, int priority);
extern int ReferThreadStatus(int thread, ThreadStatus *status);
extern void MCPI_SetMcpGlobals__Fi(int globals);
extern void func_L01_023D38(void);
extern void SetApeGlobals__Fv(void);
extern unsigned char Initialize__3ApeQ23Ape5EInit(int what);
extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern void SAC_BeginProfiling__Fv(void);
extern void SAC_EndProfiling__Fv(void);
extern void Begin__11ApeProfilerPCc(const char *name);
extern void End__11ApeProfiler(void);
extern int LoadANIBIFFCB__FRQ23IFF7CReaderPv(void *reader, void *user);
extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int tag, int (*read)(void *reader, void *user),
                                                             const char *name, const char *alias, int replace);
extern void SOUND_Register__Fv(void);
extern void MCPI_PowerLock__Fv(void);
extern void MCPI_PowerUnlock__Fv(void);
extern int func_L09_023EE0(void);
extern void func_L01_0250E8(void);
extern int MCPI_SendNewLevel__Fv(void);
extern void ReadAll__11ApeInputMgr(void);
extern int BeginUpdate__3Ape(void);
extern void EndUpdate__3Ape(void);
extern void BeginRender__3Agl(void);
extern void EndRender__3Agl(void);
extern GameMode UPDATE_GetGameMode__Fv(void);
extern int UPDATE_GameModeLoop__Fv(void);
extern void SanzHotSpotReset__Fv(void);
extern ApeInst *Inst__3Ape(void);
extern void Update__12ApeLevelInstfP15AglRenderTarget(void *level, float dt, AglTarget *target);
extern void Render__12ApeLevelInstP15AglRenderTarget(void *level, AglTarget *target);
extern void UTIL_DrawFlatShadedRect__FiiUiUiUiUc(int x, int y, unsigned int w, unsigned int h, unsigned int color, int layer);
extern void MemCardMgrUpdate__14MemCardManager(MemCardManager *self);
extern void RenderBegin__19AglRenderTargetBase(AglTarget *target);
extern void RenderEnd__19AglRenderTargetBase(AglTarget *target);
extern int VID_IsMovieEnabled__Fv(void);
extern int VID_IsMoviePlaying__Fv(void);
extern void VID_MovieRender__Fv(void);
extern void DrawAll3DDrawObj__14DrawObjManager(DrawObjManager *mgr);
extern void DrawAll2DDrawObj__14DrawObjManager(DrawObjManager *mgr);
extern void RenderHackGeoInstance__14DrawObjManager14RenderHackMode(DrawObjManager *mgr, int mode);
extern ByteVar D_L09_0040D0DA;
extern unsigned char _11ApeProfiler$s_profiling;
extern void *g_pWadBuffer;
extern unsigned int g_frameCount;
extern unsigned char D_L09_00274DF8;
extern SkyView *D_L09_00274DFC;
extern const char D_L09_002B9500[];
extern const char D_L09_002B9520[];
extern const char D_L09_002B9540[];

static __inline__ void SetFrameCount(unsigned int count)
{
    g_frameCount = count;
}

/* Waits until the launcher has cleared its request flag. */
#define WAIT_FOR_LAUNCHER()                                 \
    do {                                                    \
        McpState *mcp = g_pMcpGlobals.instance;             \
    wait:                                                   \
        if (Mcp_f39(mcp)) {                                 \
            goto wait;                                      \
        }                                                   \
    } while (0)

/* Asks the launcher to answer, then sets the platform flags for the new level. */
#define RESTART_PLATFORM()                                  \
    do {                                                    \
        g_pMcpGlobals.instance->flags.bits.f39 = 1;         \
        WAIT_FOR_LAUNCHER();                                \
        gplatformGlobals.flags.bits.f35 = 0;                \
        gplatformGlobals.flags.bits.f37 = 0;                \
        g_pMcpGlobals.instance->flags.bits.f36 = 1;         \
    } while (0)

int main_GameStart__Fi(int globals)
{
    ThreadStatus status;
    GameMode gameMode;
    unsigned int mode;
    unsigned int used;
    unsigned int now;
    int thread;
    int loaded;

    thread = GetThreadId();
    ChangeThreadPriority(thread, 45);
    ReferThreadStatus(thread, &status);
    MCPI_SetMcpGlobals__Fi(globals);
    func_L01_023D38();
    SetApeGlobals__Fv();
    D_L09_0040D0DA.value = 0x10;
    used = gplatformGlobals.used;
    if (!Initialize__3ApeQ23Ape5EInit(0xFFFF)) {
        return 0;
    }
    now = gplatformGlobals.used;
    used = now - used;
    Printf__6ApeLogPCce(D_L09_002B9500, used >> 10);
    Printf__6ApeLogPCce(D_L09_002B9520, now >> 10);
    SAC_BeginProfiling__Fv();
    if (_11ApeProfiler$s_profiling) {
        Begin__11ApeProfilerPCc(D_L09_002B9540);
    }
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x42494E41, LoadANIBIFFCB__FRQ23IFF7CReaderPv, 0, 0, 1);
    SOUND_Register__Fv();
    MCPI_PowerLock__Fv();
    g_pWadBuffer = 0;
    loaded = func_L09_023EE0();
    MCPI_PowerUnlock__Fv();
    if (_11ApeProfiler$s_profiling) {
        End__11ApeProfiler();
    }
    SAC_EndProfiling__Fv();
    if (loaded) {
        if (Mcp_f37(g_pMcpGlobals.instance)) {
            RESTART_PLATFORM();
        }
        while (g_pMcpGlobals.instance->command == -1) {
            ReadAll__11ApeInputMgr();
            BeginUpdate__3Ape();
            SetFrameCount(g_frameCount + 1);
            gameMode = UPDATE_GetGameMode__Fv();
            mode = gameMode.mode;
            SanzHotSpotReset__Fv();
            UPDATE_GameModeLoop__Fv();
            if (mode >= 2) {
                if (g_pMcpGlobals.instance->level != 0) {
                    Update__12ApeLevelInstfP15AglRenderTarget(g_pMcpGlobals.instance->level, Inst__3Ape()->frameTime, 0);
                }
            } else {
                UTIL_DrawFlatShadedRect__FiiUiUiUiUc(0, 0, 512, 448, 0xFF000000, 30);
            }
            MemCardMgrUpdate__14MemCardManager(_14MemCardManager$s_singletonInstance.instance);
            EndUpdate__3Ape();
            BeginRender__3Agl();
            if (g_pMcpGlobals.instance->mainTarget != 0) {
                RenderBegin__19AglRenderTargetBase(g_pMcpGlobals.instance->mainTarget);
                if (g_pMcpGlobals.instance->level != 0 && mode >= 2
                    && (!VID_IsMovieEnabled__Fv() || (VID_IsMovieEnabled__Fv() && !VID_IsMoviePlaying__Fv()))) {
                    Render__12ApeLevelInstP15AglRenderTarget(g_pMcpGlobals.instance->level, g_pMcpGlobals.instance->mainTarget);
                    if (D_L09_00274DF8) {
                        g_pMcpGlobals.instance->hudTarget->view->color = D_L09_00274DFC->color;
                    }
                    D_L09_00274DF8 = 0;
                } else {
                    D_L09_00274DF8 = 1;
                }
                DrawAll3DDrawObj__14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance);
                RenderEnd__19AglRenderTargetBase(g_pMcpGlobals.instance->mainTarget);
                RenderHackGeoInstance__14DrawObjManager14RenderHackMode(_14DrawObjManager$s_singletonInstance.instance, 2);
                RenderBegin__19AglRenderTargetBase(g_pMcpGlobals.instance->hudTarget);
                VID_MovieRender__Fv();
                DrawAll2DDrawObj__14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance);
                RenderEnd__19AglRenderTargetBase(g_pMcpGlobals.instance->hudTarget);
                {
                    unsigned char *flag = *g_pMcpGlobals.instance->mainTarget->hackFlag;
                    unsigned char oldFlag = *flag;
                    AglTarget *target;
                    unsigned char oldClear;

                    *flag = 0;
                    target = g_pMcpGlobals.instance->mainTarget;
                    oldClear = target->clear;
                    target->clear = 0;
                    RenderHackGeoInstance__14DrawObjManager14RenderHackMode(_14DrawObjManager$s_singletonInstance.instance, 1);
                    *flag = oldFlag;
                    target->clear = oldClear;
                }
            }
            EndRender__3Agl();
            BeginFrame(_14DrawObjManager$s_singletonInstance.instance);
        }
    } else {
        g_pMcpGlobals.instance->command = 0;
    }
    if (loaded) {
        func_L01_0250E8();
    }
    MCPI_SendNewLevel__Fv();
    return 0;
}
