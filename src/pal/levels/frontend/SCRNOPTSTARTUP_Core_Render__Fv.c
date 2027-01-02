/* SCRNOPTSTARTUP_Core_Render__Fv -- 1096 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the start-up options screen: the background picture, the menu, the two
 * volume bars, the title and the help line at the bottom, whose text sizes depend
 * on the language. The scales of the first HUD_DefaultTextScales call are dropped, and so
 * are the results of the bounding box lookups, the box merge and the help line print.
 * The European release chooses the text sizes for more languages.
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

static __inline__ DrawObj *GetLast2D(DrawObjManager *mgr)
{
    return mgr->n2D > 0 ? &mgr->obj2D[mgr->n2D - 1] : &mgr->obj2D[0];
}

typedef struct tPAUSEMENU tPAUSEMENU;
typedef struct HUD_BoundingBox16 { int left, top, right, bottom; } HUD_BoundingBox16;

typedef struct GlobalVars {
    char pad_00[0x1C];
    int musicVolume;                        /* 0x1C */
    int soundVolume;                        /* 0x20 */
    char pad_24[0x18];
    int language;                           /* 0x3C */
} GlobalVars;

typedef struct GlobalVarsRef { GlobalVars *instance; } GlobalVarsRef;

/* The text ids of a help line. */
typedef struct HelpLine { unsigned int ids[4]; } HelpLine;

extern GlobalVarsRef pGV;
extern tPAUSEMENU D_FE_00107D10;
extern const HelpLine D_FE_00120ED0;

extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0,
    short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1,
    unsigned int color);
extern AglTexture *GetFrontEndTextureID__14DrawObjManagerUi(unsigned int id);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX,
    float scaleY, float angle, unsigned int color, float time);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void ModifyMarginsByOffset__17HUD_BoundingBox16ss(HUD_BoundingBox16 *box, short x, short y);
extern int HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first, unsigned int second,
    float firstTime, float secondTime);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short x0, short y0, short x1, short y1, float scaleX,
    float scaleY, unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3, float angle);
extern float *HUD_DefaultTextScales__Fv(void);
extern int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *ids, HUD_BoundingBox16 *box,
    float *scales);

static __inline__ void DrawPlainWidget(unsigned int widget)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void SCRNOPTSTARTUP_Core_Render__Fv(void)
{
    HUD_BoundingBox16 box;

    if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272, 0xFFFFFFFF) != 0) {
        GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
    }
    if (HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFrontEndTextureID__14DrawObjManagerUi(0),
            0, 0, 480, 272, 0, 0, GetFrontEndTextureID__14DrawObjManagerUi(0)->width,
            GetFrontEndTextureID__14DrawObjManagerUi(0)->height, 0xFFFFFFFF) != 0) {
        GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
    }
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_FE_00107D10);

    DrawPlainWidget(0x290);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x90, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x6E0));
    DrawPlainWidget(0x289);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x89, &box, 0.0f);
    ModifyMarginsByOffset__17HUD_BoundingBox16ss(&box, 1, 1);
    box.right = box.left + (short)(GetWidth__17HUD_BoundingBox16(&box) * (pGV.instance->soundVolume / 255.0f)) + 1;
    box.left++;
    HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 1.0f, 1.0f,
        0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);

    {
        HelpLine line = D_FE_00120ED0;
        float *scales;

        HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, 0x94, 0x93, 0.0f, 0.0f);
        box.left = 10;
        box.right = 470;
        HUD_DefaultTextScales__Fv();
        switch (pGV.instance->language) {
        case 2:
        case 3:
        case 11:
            scales = HUD_DefaultTextScales__Fv() + 4;
            break;
        case 1:
        case 9:
        case 10:
            scales = HUD_DefaultTextScales__Fv() + 2;
            break;
        case 4:
        case 6:
            scales = HUD_DefaultTextScales__Fv() + 3;
            break;
        default:
            scales = HUD_DefaultTextScales__Fv() + 1;
            break;
        }
        HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(line.ids, &box, scales);
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x8F, &box, 0.0f);
    ModifyMarginsByOffset__17HUD_BoundingBox16ss(&box, 1, 1);
    box.right = box.left + (short)(GetWidth__17HUD_BoundingBox16(&box) * (pGV.instance->musicVolume / 255.0f)) + 1;
    box.left++;
    HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 1.0f, 1.0f,
        0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
