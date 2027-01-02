/* SCRNVENDOR_Render__Fv -- 4304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the vendor screen. The item list is always drawn. While browsing it adds
 * the ownership mark of the selected item, its model, name and description, the
 * button prompts, the price and the bolts the player has. While buying it draws
 * the confirmation: price, bolts, the wrapped item name and, for ammunition, a
 * dimmed background with the instructions and the quantity. The price turns red
 * when the player cannot pay it.
 * In the European release the ammunition of gadgets 13 and 11 has a text of its own in
 * language 9, and all ammunition names are drawn at 0.95 of the size there.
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

typedef struct tFontPrintWindowData {
    int left, top, right, bottom;           /* 0x00 */
    short marginX, marginY;                 /* 0x10 */
    const char *text;                       /* 0x14 */
    char pad_18[8];
    unsigned int flags;                     /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll;               /* 0x39 */
    char pad_3A[0x1A];
} tFontPrintWindowData;

typedef struct PrintWrapDesc { int words[8]; } PrintWrapDesc;

typedef struct tICONMENU_NODE {
    char pad_00[0xC];
    int kind;                               /* 0x0C */
    unsigned int gadget;                    /* 0x10 */
    unsigned int mod;                       /* 0x14 */
} tICONMENU_NODE;

typedef struct tICONMENU { int words[1]; } tICONMENU;

typedef struct ItemDef {
    char pad_00[0x10];
    int nameId;                             /* 0x10 */
    int descriptionId;                      /* 0x14 */
} ItemDef;

typedef struct GlobalVars {
    char pad_00[0x3C];
    int language;                           /* 0x3C */
    char pad_40[0xE88];
    unsigned int bolts;                     /* 0xEC8 */
} GlobalVars;

typedef struct PLAYER PLAYER;
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(tFontPrintWindowData *window, float scaleX, float scaleY);
extern void HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(PrintWrapDesc *desc, unsigned short width, char *text);
extern void HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(const PrintWrapDesc *desc, short x, short y, const char *text);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern void HUD_DisableScissoring__Fv(void);
extern tICONMENU_NODE *ICONMENU_GetCurrentItemNode__FP9tICONMENU(tICONMENU *menu);
extern void ICONMENU_Render__FP9tICONMENU(tICONMENU *menu);
extern int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern void SCRNVENDOR_RenderMoby__Fv(void);
extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern int GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(int character, unsigned int gadget);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void WEAPON_GetWeaponAmmoName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int plural, unsigned int size);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int full, unsigned int size);
extern void LOCDBASE_StringToNUpper__FPcUi(char *text, unsigned int size);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern int sprintf(char *out, const char *format, ...);
extern GlobalVars *pGV;
extern PLAYER *g_pActivePlayer;
extern int D_L03_0028F3C8;
extern unsigned int D_L03_0028F3D0;
extern int D_L03_0028F3D4;
extern unsigned char D_L03_0028F3D8;
extern unsigned char D_L03_0028F3DA;
extern tICONMENU_NODE *D_L03_002904F0;
extern tICONMENU D_L03_003D4678;
extern tFontPrintWindowData D_L03_003D46E0;
extern const char D_L03_002C90F0[];

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

static __inline__ void GetCurrentAmmoName(PLAYER *player, char *out, unsigned int gadget)
{
    WEAPON_GetWeaponAmmoName__FP6PLAYERPcUiUibUi(player, out, gadget, GADGET_GetCurrentPowerLevel__FUi(gadget), 1, 0xFF);
}

static __inline__ void GetCurrentWeaponName(PLAYER *player, char *out, unsigned int gadget)
{
    WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(player, out, gadget, GADGET_GetCurrentPowerLevel__FUi(gadget), 0, 0xFF);
}

void SCRNVENDOR_Render__Fv(void)
{
    char text[256];
    HUD_BoundingBox16 box;
    PrintWrapDesc wrap;
    HUD_BoundingBox16 itemBox;
    ItemDef *gadgetDef = 0;
    int canPay = 0;
    tICONMENU_NODE *node;

    text[0] = 0;
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    node = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L03_003D4678);
    HUD_SetWidgetVisibility__FUib(0x3BE, 0);
    HUD_SetWidgetVisibility__FUib(0x3C1, 0);
    HUD_DrawScreen__FUiUif(0x30, 0xFFFFFFFF, 0.0f);
    if (node != 0 && !SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node))
        gadgetDef = GADGET_GetDataDef__FUi(node->gadget);
    ICONMENU_Render__FP9tICONMENU(&D_L03_003D4678);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x20A, &itemBox, 0.0f);
    switch (D_L03_0028F3C8) {
    case 4:
        HUD_SetWidgetVisibility__FUib(0x3BE, 1);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x215, &itemBox, 0.0f);
        if (gadgetDef != 0) {
            if (GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(0, node->gadget)) {
                HUD_SetColorTargetColor__FUi(0x400000FF);
                DrawWidget(0x3BE, 4);
                HUD_FontSetColor__FUi(0xFF0000FF);
                HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&itemBox), itemBox.bottom, GetStr__Fi(0x701));
            } else if (GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(1, node->gadget)) {
                HUD_SetColorTargetColor__FUi(0x40FF0000);
                DrawWidget(0x3BE, 4);
                HUD_FontSetColor__FUi(0xFFFF0000);
                HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&itemBox), itemBox.bottom, GetStr__Fi(0x700));
            }
        }
        HUD_FontSetColor__FUi(0xFFFFFFFF);
        SCRNVENDOR_RenderMoby__Fv();
        if ((gadgetDef != 0 && D_L03_0028F3D8) || SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
            float scale = 1.0f;
            int offset = 0;

            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x20A, &itemBox, 0.0f);
            if (pGV->language != 0) {
                scale = 0.85f;
                offset = 4;
            }
            {
                tFontPrintWindowData window;

                HUD_SetUseEncodedTextColorTo__Fb(0);
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x20A, &itemBox, 0.0f);
                HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window,
                    GetCenterX__17HUD_BoundingBox16(&itemBox), GetCenterY__17HUD_BoundingBox16(&itemBox) - offset,
                    GetWidth__17HUD_BoundingBox16(&itemBox), GetHeight__17HUD_BoundingBox16(&itemBox) + offset, 0);
                window.flags |= 0x4F;
                if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
                    strncpy(text, GetStr__Fi(0x715), 0xFF);
                    LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                    window.text = text;
                    HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, scale, scale);
                } else if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
                    GetCurrentAmmoName(g_pActivePlayer, text, node->gadget);
                    LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                    window.text = text;
                    if (pGV->language == 9) {
                        if (node->gadget == 13) {
                            window.text = GetStr__Fi(0x171);
                        } else if (node->gadget == 11) {
                            window.text = GetStr__Fi(0x16C);
                        }
                        scale = 0.95f;
                    }
                    HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, scale, scale);
                } else if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
                    strncpy(text, GetStr__Fi(GADGET_GetModDef__FUi(node->mod)->nameId), 0xFF);
                    window.text = text;
                    HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, scale, scale);
                } else if (SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(node)) {
                    WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(g_pActivePlayer, text, node->gadget, 4, 0, 0xFF);
                    LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                    HUD_FontSetColor__FUi(0xFFFFFF89);
                    HUD_SetUseEncodedTextColorTo__Fb(0);
                    window.text = text;
                    HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, scale, scale);
                    HUD_FontSetColor__FUi(0xFFFFFFFF);
                    HUD_SetUseEncodedTextColorTo__Fb(1);
                } else {
                    GetCurrentWeaponName(g_pActivePlayer, text, node->gadget);
                    LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                    window.text = text;
                    HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, scale, scale);
                }
                HUD_SetUseEncodedTextColorTo__Fb(1);
            }
        }
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x206, &box, 0.0f);
        if (node == 0) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x210, &box, 0.0f);
            {
                char message[256];

                strncpy(message, GetStr__Fi(0x718), 0xFF);
                LOCDBASE_StringToNUpper__FPcUi(message, 0x20);
                HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, message, 1.1f, 1.1f);
            }
        } else {
            if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
                D_L03_003D46E0.text = GetStr__Fi(0x716);
            } else if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
                ItemDef *def = GADGET_GetModDef__FUi(node->mod);

                if (def != 0)
                    D_L03_003D46E0.text = GetStr__Fi(def->descriptionId);
            } else if (node->gadget != 0) {
                ItemDef *def = GADGET_GetDataDef__FUi(node->gadget);

                if (def != 0)
                    D_L03_003D46E0.text = GetStr__Fi(def->descriptionId);
            }
            if (D_L03_002904F0 != node) {
                HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L03_003D46E0);
                D_L03_002904F0 = node;
            }
            HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L03_003D46E0);
        }
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x211, &box, 0.0f);
        if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x757));
        else
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x702));
        HUD_SetWidgetVisibility__FUib(0x3C1, 1);
        DrawWidget(0x3C1, 0);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1FF, &box, 0.0f);
        HUD_FontPrintRight__FssPCc(box.right, box.bottom, GetStr__Fi(0x6B9));
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x206, &box, 0.0f);
        if (D_L03_0028F3DA) {
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x6CA));
        } else {
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x6B4));
            HUD_FontSetColor__FUi(0xFF0000D0);
            HUD_FontPrintLeft__FssPCc(box.left + 18, box.bottom, GetStr__Fi(0x6CB));
            HUD_FontSetColor__FUi(0xFFFFFFFF);
        }
        if (D_L03_0028F3D8) {
            if (D_L03_0028F3C8 == 5 && SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x207, &box, 0.0f);
                if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
                    HUD_FontSetColor__FUi(0xFF00C896);
                sprintf(text, D_L03_002C90F0, GetStr__Fi(0x6F9), D_L03_0028F3D0);
                HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);
                canPay = D_L03_0028F3D0 < pGV->bolts;
            } else {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x207, &box, 0.0f);
                if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
                    HUD_FontSetColor__FUi(0xFF00C896);
                sprintf(text, D_L03_002C90F0, GetStr__Fi(0x6F9), D_L03_0028F3D0);
                HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);
                canPay = D_L03_0028F3D0 < pGV->bolts;
            }
        }
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x200, &box, 0.0f);
        HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);
        HUD_FontSetColor__FUi(canPay ? 0xFFFFFFFF : 0xFF0000D0);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x208, &box, 0.0f);
        sprintf(text, D_L03_002C90F0, GetStr__Fi(0x6FF), pGV->bolts);
        HUD_FontPrintRight__FssPCc(box.right, box.bottom, text);
        break;
    case 5:
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x211, &box, 0.0f);
        if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x757));
        else
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x702));
        HUD_SetWidgetVisibility__FUib(0x3C1, 1);
        DrawWidget(0x3C1, 0);
        if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
            if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272, 0xB0000000))
                GetLast2D(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
            {
                HUD_BoundingBox16 windowBox;
                tFontPrintWindowData window;
                char quantity[256];

                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x209, &windowBox, 0.0f);
                HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window,
                    GetCenterX__17HUD_BoundingBox16(&windowBox), GetCenterY__17HUD_BoundingBox16(&windowBox),
                    GetWidth__17HUD_BoundingBox16(&windowBox), GetHeight__17HUD_BoundingBox16(&windowBox), 0x40602020);
                window.flags |= 0x840;
                window.autoScroll = 0;
                window.text = GetStr__Fi(0x72E);
                HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&window);
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x203, &windowBox, 0.0f);
                if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
                    HUD_FontSetColor__FUi(0xFF00C896);
                sprintf(quantity, GetStr__Fi(0x730), D_L03_0028F3D4);
                HUD_FontPrintLeft__FssPCc(windowBox.left, windowBox.bottom, quantity);
            }
        }
        SCRNVENDOR_RenderMoby__Fv();
        if (D_L03_0028F3D8) {
            if (D_L03_0028F3C8 == 5 && SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x207, &box, 0.0f);
                if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
                    HUD_FontSetColor__FUi(0xFF00C896);
                sprintf(text, D_L03_002C90F0, GetStr__Fi(0x6F9), D_L03_0028F3D0);
                HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);
                canPay = D_L03_0028F3D0 < pGV->bolts;
            } else {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x207, &box, 0.0f);
                if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0x10)
                    HUD_FontSetColor__FUi(0xFF00C896);
                sprintf(text, D_L03_002C90F0, GetStr__Fi(0x6F9), D_L03_0028F3D0);
                HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);
                canPay = D_L03_0028F3D0 < pGV->bolts;
            }
        }
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x200, &box, 0.0f);
        HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);
        HUD_FontSetColor__FUi(canPay ? 0xFFFFFFFF : 0xFF0000D0);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x208, &box, 0.0f);
        sprintf(text, D_L03_002C90F0, GetStr__Fi(0x6FF), pGV->bolts);
        HUD_FontPrintRight__FssPCc(box.right, box.bottom, text);
        HUD_FontSetColor__FUi(0xFFFFFFFF);
        if (D_L03_0028F3D8) {
            HUD_BoundingBox16 nameBox;

            HUD_SetUseEncodedTextColorTo__Fb(0);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x20A, &nameBox, 0.0f);
            if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
                strncpy(text, GetStr__Fi(0x715), 0xFF);
                LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&wrap, GetWidth__17HUD_BoundingBox16(&nameBox), text);
                HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&wrap, GetCenterX__17HUD_BoundingBox16(&nameBox), GetCenterY__17HUD_BoundingBox16(&nameBox), text);
            } else if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
                GetCurrentAmmoName(g_pActivePlayer, text, node->gadget);
                LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&wrap, GetWidth__17HUD_BoundingBox16(&nameBox), text);
                HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&wrap, GetCenterX__17HUD_BoundingBox16(&nameBox), GetCenterY__17HUD_BoundingBox16(&nameBox), text);
            } else if (SCRNVENDOR_IsTitan__FP14tICONMENU_NODE(node)) {
                WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(g_pActivePlayer, text, node->gadget, 4, 0, 0xFF);
                LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                HUD_FontSetColor__FUi(0xFFFFFF89);
                HUD_SetUseEncodedTextColorTo__Fb(0);
                HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&wrap, GetWidth__17HUD_BoundingBox16(&nameBox), text);
                HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&wrap, GetCenterX__17HUD_BoundingBox16(&nameBox), GetCenterY__17HUD_BoundingBox16(&nameBox), text);
                HUD_FontSetColor__FUi(0xFFFFFFFF);
                HUD_SetUseEncodedTextColorTo__Fb(1);
            } else {
                GetCurrentWeaponName(g_pActivePlayer, text, node->gadget);
                LOCDBASE_StringToNUpper__FPcUi(text, 0x40);
                HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&wrap, GetWidth__17HUD_BoundingBox16(&nameBox), text);
                HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&wrap, GetCenterX__17HUD_BoundingBox16(&nameBox), GetCenterY__17HUD_BoundingBox16(&nameBox), text);
            }
            HUD_SetUseEncodedTextColorTo__Fb(1);
        }
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x206, &box, 0.0f);
        HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x6CA));
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1FF, &box, 0.0f);
        HUD_FontPrintRight__FssPCc(box.right, box.bottom, SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node) ? GetStr__Fi(0x71D) : GetStr__Fi(0x6B9));
        break;
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        ;
    }
    HUD_DisableScissoring__Fv();
}
