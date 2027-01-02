/* PAUSEMODE_Render__Fv -- 368 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Renders one frame of the pause mode in the front end: sets the camera up, opens the
 * normal render of the game mode behind the menu, then draws the menu, the fade and the
 * topmost HUD layer.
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

typedef struct PauseModeData {
    int mode;                               /* 0x00 */
    int previousMode;                       /* 0x04 */
    int w08;
    unsigned int screen;                             /* 0x0C */
} PauseModeData;

extern PauseModeData g_PauseModeData;
extern unsigned char D_FE_000FB700;
typedef struct Fov { float value; } Fov;
extern const Fov D_FE_000FB694;
extern const float D_FE_000FB698;
extern unsigned char g_cam_updatedThisFrame;
extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void CAMERA_SetFov__Ff(float fov);
extern float CAMERA_GetDefaultFov__Fv(void);
extern void CAMERA_CommitToDisplay__Fv(void);
extern int MEMCARDCLIENT_GetCurrentInternalOperation__Fb(unsigned char any);
extern void UPDATE_OpenNormalLoopRender__Fv(void);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void FADEOVERLAY_Render__Fv(void);
extern void HUD_RenderUberTopNoMatterWhat__Fv(void);
extern void SYSTEM_EndFrame__Fv(void);

void PAUSEMODE_Render__Fv(void)
{
    if (!D_FE_000FB700) {
        UPDATE_BeginFrame__Fb(1);
        CAMERA_SetFov__Ff(D_FE_000FB694.value);
        g_cam_updatedThisFrame = 1;
        CAMERA_CommitToDisplay__Fv();
        switch (g_PauseModeData.screen) {
        case 2:
        case 10:
        case 18:
        case 29:
            break;
        default: {
            int operation = MEMCARDCLIENT_GetCurrentInternalOperation__Fb(0);
            if (operation != 15 && operation != 8 && operation != 16) {
                UPDATE_OpenNormalLoopRender__Fv();
            }
            break;
        }
        }
        if (g_PauseModeData.screen == 10 || g_PauseModeData.screen == 18 || g_PauseModeData.screen == 29) {
            CAMERA_SetFov__Ff(CAMERA_GetDefaultFov__Fv());
        } else {
            CAMERA_SetFov__Ff(D_FE_000FB698);
        }
        CAMERA_CommitToDisplay__Fv();
        HUD_ResetHudRenderStates__Fv();
        if (_14MemCardManager$s_singletonInstance.instance->gameMode != 0) {
            DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;
            mgr->hackLayer = 28;
            mgr->useHackLayer = 1;
            FADEOVERLAY_Render__Fv();
            _14DrawObjManager$s_singletonInstance.instance->useHackLayer = 0;
        } else {
            FADEOVERLAY_Render__Fv();
        }
        HUD_RenderUberTopNoMatterWhat__Fv();
        SYSTEM_EndFrame__Fv();
    }
}
