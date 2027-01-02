/* SCRNMAP_Render__Fv -- 1460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the map screen: background and frame, the name of the current level,
 * the scrolled and zoomed map with its icons and marker (mirrored when the
 * mirror cheat is on), then the button prompts and their two 3D widgets.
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

static __inline__ DrawObj *GetLast2D(DrawObjManager *mgr)
{
    return mgr->n2D > 0 ? &mgr->obj2D[mgr->n2D - 1] : &mgr->obj2D[0];
}

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
} HUD_BoundingBox16;

typedef struct MapView {
    int top;                                /* 0x00 */
    int left;                               /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
    int x;                                  /* 0x10 */
    int y;                                  /* 0x14 */
} MapView;

typedef struct GlobalVars {
    char pad_00[0xECC];
    unsigned int levelId;                   /* 0xECC */
} GlobalVars;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
extern int CHEAT_IsActive__FUi(unsigned int cheat);

extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern void HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern char *GetStr__Fi(int id);
extern float HUD_FitScale__FPcUiPf(char *text, unsigned int width, float *out);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern int GAMEMAP_IsMapValid__Fv(void);
extern int GAMEMAP_IsMapLoaded__Fv(void);
extern void GAMEMAP_WorldToMap__FffPfT2(float x, float y, float *mapX, float *mapY);
extern const char *GAMELOCDBASE_GetCitPlanName__FUib(unsigned int level, int upper);
extern void HUD_SetScissoring__FUsUsUsUsb(unsigned short x, unsigned short y, unsigned short w, unsigned short h, int on);
extern void HUD_DisableScissoring__Fv(void);
extern AglTexture *GetHUDMapTextureID__14DrawObjManager(void);

extern void HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(AglTexture *texture, short x, short y, unsigned short w, unsigned short h,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

extern void SCRNMAP_RenderMapIcons__Fv(void);
extern void SCRNMAP_TransformMapToView__FffPsT2(float mapX, float mapY, short *x, short *y);
extern void SCRNMAP_DrawMarkerLocator__FssUiUiUi(short x, short y, unsigned int size, unsigned int color, unsigned int color2);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern GlobalVars *pGV;
extern float g_ZoomFactor;
extern float g_MarkerX;
extern float g_MarkerY;
extern unsigned int D_L03_0028C674;
extern unsigned char D_L03_0028C5FC;
extern int D_L03_0028C5EC;
extern int D_L03_0028C5F0;
extern MapView D_L03_003D3C68;

static __inline__ void DrawBox(const HUD_BoundingBox16 *box, unsigned int color)
{
    HUD_DrawRectangleSimpleArea__FssssUi(box->left, box->top, box->right, box->bottom, color);
}

static __inline__ void DrawWidget(unsigned int widget)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void SCRNMAP_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    int mirrored = CHEAT_IsActive__FUi(3);
    short viewX;
    short viewY;
    float mapX;
    float mapY;
    float scale;

    if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272, 0xFF100000)) {
        GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
    }
    HUD_SetWidgetVisibility__FUib(0x39D, 0);
    HUD_SetWidgetVisibility__FUib(0x321, 0);
    HUD_DrawScreen__FUiUif(0x29, 0xFFFFFFFF, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x19E, &box, 0.0f);
    DrawBox(&box, D_L03_0028C674);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x19F, &box, 0.0f);
    if (GAMEMAP_IsMapValid__Fv()) {
        const char *name = GAMELOCDBASE_GetCitPlanName__FUib(pGV->levelId, 0);

        if (name != 0) {
            HUD_SetUseEncodedTextColorTo__Fb(0);
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, name);
            HUD_SetUseEncodedTextColorTo__Fb(1);
        } else {
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x6B8));
        }
    }
    mapX = 0.0f;
    mapY = 0.0f;
    viewX = 0;
    viewY = 0;
    if (D_L03_0028C5FC && GAMEMAP_IsMapValid__Fv()) {
        if (GAMEMAP_IsMapLoaded__Fv()) {
            HUD_SetScissoring__FUsUsUsUsb(D_L03_003D3C68.left, D_L03_003D3C68.top, D_L03_003D3C68.right, D_L03_003D3C68.bottom, 1);
            if (mirrored) {
                HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(GetHUDMapTextureID__14DrawObjManager(),
                    D_L03_003D3C68.x - D_L03_0028C5EC * g_ZoomFactor, D_L03_003D3C68.y + D_L03_0028C5F0 * g_ZoomFactor, 512.0f * g_ZoomFactor, 512.0f * g_ZoomFactor,
                    0x1FF, 0, 0, 0x1FF, 0xFFFFFFFF);
            } else {
                HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(GetHUDMapTextureID__14DrawObjManager(),
                    D_L03_003D3C68.x + D_L03_0028C5EC * g_ZoomFactor, D_L03_003D3C68.y + D_L03_0028C5F0 * g_ZoomFactor, 512.0f * g_ZoomFactor, 512.0f * g_ZoomFactor,
                    0, 0, 0x1FF, 0x1FF, 0xFFFFFFFF);
            }
            SCRNMAP_RenderMapIcons__Fv();
            GAMEMAP_WorldToMap__FffPfT2(g_MarkerX, g_MarkerY, &mapX, &mapY);
            SCRNMAP_TransformMapToView__FffPsT2(mapX, mapY, &viewX, &viewY);
            SCRNMAP_DrawMarkerLocator__FssUiUiUi(viewX, viewY, 12, 0xA0000000, 0xFFFFFFFF);
            HUD_DisableScissoring__Fv();
        }
    } else {
        HUD_FontPrintCenter__FssPCc(240, 136, GetStr__Fi(0x796));
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1A0, &box, 0.0f);
    HUD_FontPrintRight__FssPCc(box.right, box.bottom, GetStr__Fi(0x6B9));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1A1, &box, 0.0f);
    HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x749));
    HUD_SetWidgetVisibility__FUib(0x39D, 1);
    HUD_SetWidgetVisibility__FUib(0x321, 1);
    DrawWidget(0x39D);
    DrawWidget(0x321);
    scale = MIN(HUD_FitScale__FPcUiPf(GetStr__Fi(0x6B6), 460, 0), HUD_FitScale__FPcUiPf(GetStr__Fi(0x6B5), 460, 0));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x19C, &box, 0.0f);
    HUD_FontPrintLeftScaled__FssPCcff(box.left, box.bottom, GetStr__Fi(0x6B6), scale, scale);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x19D, &box, 0.0f);
    HUD_FontPrintLeftScaled__FssPCcff(box.left, box.bottom, GetStr__Fi(0x6B5), scale, scale);
}
