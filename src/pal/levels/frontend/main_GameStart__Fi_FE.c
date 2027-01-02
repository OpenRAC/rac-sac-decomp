/* main_GameStart__Fi -- 700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Entry point of the front end module: starts the engine, loads the front end,
 * runs the loop (game mode update, start-up movie, 2D drawing, launcher
 * messages) as long as the launcher asks for it, then unloads and requests the
 * next level.
 * Adapted from rac-sac-decomp src/levels/shared/main_GameStart__Fi_L24.c.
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
    DrawObj obj3D[0x109];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1000];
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
    int fontTex[2];                         /* +0x58 */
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

static __inline__ void ClearMap(BinMap *map)
{
    map->count = 0;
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
    mgr->wF0 = 0;
    mgr->dropObjs = 0;
}

typedef struct ByteVar { unsigned char value; } ByteVar;

extern void MCPI_SetMcpGlobals__Fi(int globals);
extern int GetThreadId(void);
extern int ChangeThreadPriority(int thread, int priority);
extern int MCPI_Init__Fv(void);
extern void SetApeGlobals__Fv(void);
extern unsigned char Initialize__3ApeQ23Ape5EInit(int what);
extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern void MCPI_PowerLock__Fv(void);
extern void MCPI_PowerUnlock__Fv(void);
extern int func_FE_03C460(void);
extern void func_FE_03DE98(void);
extern void ReadAll__11ApeInputMgr(void);
extern int BeginUpdate__3Ape(void);
extern void EndUpdate__3Ape(void);
extern int UPDATE_GameModeLoop__Fv(void);
extern void BeginRender__3Agl(void);
extern void EndRender__3Agl(void);
extern void RenderBegin__19AglRenderTargetBase(AglTarget *target);
extern void RenderEnd__19AglRenderTargetBase(AglTarget *target);
extern void VID_LevelStartup_MovieRender__FPb(unsigned char *skipUpdate);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void DrawAll2DDrawObj__14DrawObjManager(DrawObjManager *mgr);
extern void MCPI_HandleMessages__Fb(unsigned char wait);
extern int MCPI_SendNewLevel__Fv(void);
extern ByteVar D_FE_0022540A;
extern unsigned char s_SkipGameUpdate;
extern const char *D_FE_0010532C;
extern unsigned int g_frameCount;
extern const char D_FE_001208F8[];
extern const char D_FE_00120918[];

/* The holder of the live draw object manager. */
static __inline__ DrawObjManagerRef *Singleton(void)
{
    return &_14DrawObjManager$s_singletonInstance;
}

/* Prints the notice in the middle of the screen when there is one. */
static __inline__ void PrintNotice(const char **text)
{
    if (*text != 0) {
        HUD_FontPrintLeft__FssPCc(40, 240, *text);
    }
}

int main_GameStart__Fi(int globals)
{
    unsigned int used;
    unsigned int now;

    MCPI_SetMcpGlobals__Fi(globals);
    ChangeThreadPriority(GetThreadId(), 45);
    MCPI_Init__Fv();
    SetApeGlobals__Fv();
    D_FE_0022540A.value = 0x10;
    used = gplatformGlobals.used;
    if (!Initialize__3ApeQ23Ape5EInit(0xFFFF)) {
        return 0;
    }
    now = gplatformGlobals.used;
    used = now - used;
    Printf__6ApeLogPCce(D_FE_001208F8, used >> 10);
    Printf__6ApeLogPCce(D_FE_00120918, now >> 10);
    MCPI_PowerLock__Fv();
    func_FE_03C460();
    MCPI_PowerUnlock__Fv();
    if (Mcp_f37(g_pMcpGlobals.instance)) {
        gplatformGlobals.flags.bits.f35 = 0;
        gplatformGlobals.flags.bits.f37 = 0;
        g_pMcpGlobals.instance->flags.bits.f36 = 1;
    }
    while (g_pMcpGlobals.instance->command == -1) {
        g_frameCount++;
        ReadAll__11ApeInputMgr();
        BeginUpdate__3Ape();
        if (!s_SkipGameUpdate) {
            UPDATE_GameModeLoop__Fv();
        }
        EndUpdate__3Ape();
        BeginRender__3Agl();
        if (g_pMcpGlobals.instance->hudTarget != 0) {
            RenderBegin__19AglRenderTargetBase(g_pMcpGlobals.instance->hudTarget);
            VID_LevelStartup_MovieRender__FPb(&s_SkipGameUpdate);
            if (s_SkipGameUpdate) {
                PrintNotice(&D_FE_0010532C);
            }
            DrawAll2DDrawObj__14DrawObjManager(Singleton()->instance);
            RenderEnd__19AglRenderTargetBase(g_pMcpGlobals.instance->hudTarget);
        }
        EndRender__3Agl();
        BeginFrame(Singleton()->instance);
        MCPI_HandleMessages__Fb(0);
    }
    func_FE_03DE98();
    MCPI_SendNewLevel__Fv();
    return 0;
}
