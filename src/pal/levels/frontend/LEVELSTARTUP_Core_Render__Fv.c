/* LEVELSTARTUP_Core_Render__Fv -- 744 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the front end's current screen, chosen by the state of the update loop:
 * the black curtain, the title picture with its menu, the main menu or only the
 * dialogs. The European release also has the language choice screen, and draws the
 * main menu before the title picture. The two last groups of states run into each
 * other, so the first of them draws the dialogs twice.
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

typedef struct AglMaterial {
    char pad_00[0x14];
    AglTexture *texture;                    /* 0x14 */
} AglMaterial;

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
    AglMaterial *material2D;                /* +0x08 */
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

static __inline__ DrawObj *GetLast2D(DrawObjManager *mgr)
{
    return mgr->n2D > 0 ? &mgr->obj2D[mgr->n2D - 1] : &mgr->obj2D[0];
}

typedef struct tPAUSEMENU tPAUSEMENU;

extern int g_UpdateLoopState;
extern int g_RenderWhileFading;
extern unsigned int G_FrontEndBakId;
extern tPAUSEMENU g_LevelStartupMainMenu;

extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void HUD_DisableScissoring__Fv(void);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0,
    short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1,
    unsigned int color);
extern AglTexture *GetFrontEndTextureID__14DrawObjManagerUi(unsigned int id);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void LEVELSTARTUP_MainMenuRender__Fv(void);
extern void SCRN_CHOOSELANG_Render__Fv(void);
extern void HUDDIAG_Render__Fv(void);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);
extern void FADEOVERLAY_Render__Fv(void);

/* The size of the title picture, or of the plain material's while it is not loaded. */
static __inline__ int GetBakWidth(void)
{
    if (GetFrontEndTextureID__14DrawObjManagerUi(G_FrontEndBakId) != 0) {
        return GetFrontEndTextureID__14DrawObjManagerUi(G_FrontEndBakId)->width;
    }
    return _14DrawObjManager$s_singletonInstance.instance->material2D->texture->width;
}

static __inline__ int GetBakHeight(void)
{
    if (GetFrontEndTextureID__14DrawObjManagerUi(G_FrontEndBakId) != 0) {
        return GetFrontEndTextureID__14DrawObjManagerUi(G_FrontEndBakId)->height;
    }
    return _14DrawObjManager$s_singletonInstance.instance->material2D->texture->height;
}

void LEVELSTARTUP_Core_Render__Fv(void)
{
    int width;
    int height;

    HUD_SetGuWidgetRenderState__Fv();
    HUD_ResetHudRenderStates__Fv();
    HUD_DisableScissoring__Fv();
    switch (g_UpdateLoopState) {
    case 4:
        SCRN_CHOOSELANG_Render__Fv();
        break;
    case 5:
        switch (g_RenderWhileFading) {
        case 4:
            SCRN_CHOOSELANG_Render__Fv();
            break;
        case 12:
            LEVELSTARTUP_MainMenuRender__Fv();
            break;
        default:
            if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272, 0xFF000000) != 0) {
                GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
            }
            break;
        }
        break;
    case 12:
        LEVELSTARTUP_MainMenuRender__Fv();
        width = GetBakWidth();
        height = GetBakHeight();
        if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272, 0xFFFFFFFF) != 0) {
            GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
        }
        if (HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
                GetFrontEndTextureID__14DrawObjManagerUi(G_FrontEndBakId), 0, 0, 480, 272, 0, 0, width, height,
                0xFFFFFFFF) != 0) {
            GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
        }
        PAUSEMENU_Render__FP10tPAUSEMENU(&g_LevelStartupMainMenu);
        /* fall through */
    case 1:
    case 2:
    case 42:
        HUDDIAG_Render__Fv();
        break;
    case 22:
    case 28:
    case 29:
    case 30:
    case 31:
    case 37:
    case 39:
    case 40:
        LEVELSTARTUP_MainMenuRender__Fv();
        HUDDIAG_Render__Fv();
        if (g_UpdateLoopState == 28 || g_UpdateLoopState == 29) {
            HUD_FontPrintRight__FssPCc(448, 240, GetStr__Fi(0xA98));
        }
        break;
    case 13:
    case 14:
    case 15:
    case 19:
    case 23:
    case 24:
    case 25:
    case 26:
    case 41:
        HUDDIAG_Render__Fv();
        /* fall through */
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
        HUDDIAG_Render__Fv();
        break;
    }
    FADEOVERLAY_Render__Fv();
}
