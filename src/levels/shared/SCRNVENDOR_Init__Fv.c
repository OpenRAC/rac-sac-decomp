/* SCRNVENDOR_Init__Fv -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the vendor screen: resets its state, sets up the window for the item
 * description and selects the ammo refill entry of the menu if there is one.
 */

typedef struct tICONMENU_NODE {
    char pad_00[0xC];
    int kind;                   /* 0x0C */
    unsigned int gadget;        /* 0x10 */
    unsigned int mod;           /* 0x14 */
    char pad_18[0x4];
} tICONMENU_NODE;

typedef struct tICONMENU {
    tICONMENU_NODE *items;      /* 0x00 */
    unsigned int count;         /* 0x04 */
    char pad_08[0x50];
} tICONMENU;

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x20];
    unsigned int flags;         /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll;   /* 0x39 */
} tFontPrintWindowData;

extern unsigned char D_L01_00265E58;
extern unsigned char D_L01_00265E59;
extern unsigned char D_L01_00265E5A;
extern unsigned char D_L01_00265E5B;
extern unsigned int D_L01_00265E50;
extern int D_L01_00265E48;
extern int D_L01_00265E64;
extern unsigned int D_L01_00265E68;
extern tFontPrintWindowData D_L01_003A9960;
extern tICONMENU D_L01_003A98F8;

extern void MCPI_PowerLock__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUD_PromptResetAndInit__Fb(int value);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void func_L01_0A8E48(void);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GADGET_SetSellableStatus__FUib(unsigned int gadget, int sellable);
extern void GADGET_SetModSellableStatus__FUiUib(unsigned int gadget, unsigned int mod, int sellable);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern int ICONMENU_SetCurrentSelectedItem__FP9tICONMENUUi(tICONMENU *menu, unsigned int index);
extern void SCRNVENDOR_UpdateMoby__Fv(void);
extern void SCRNVENDOR_InitItemGeoInst__Fv(void);

void SCRNVENDOR_Init__Fv(void)
{
    HUD_BoundingBox16 box;
    unsigned int i;

    MCPI_PowerLock__Fv();
    D_L01_00265E58 = 0;
    D_L01_00265E5A = 0;
    D_L01_00265E50 = 0;
    D_L01_00265E5B = 1;
    HUDSOUND_Play__F9eHUDSOUND(6);
    HUD_PromptResetAndInit__Fb(1);
    HUDDIAG_Terminate__Fb(1);
    func_L01_0A8E48();
    D_L01_00265E59 = 0;
    D_L01_00265E48 = 1;
    D_L01_00265E64 = 0;
    D_L01_00265E68 = 0xFFFFFFFF;
    if (GLOBALVARS_IsInReplayMode__Fv()) {
        GADGET_SetSellableStatus__FUib(10, 1);
        GADGET_SetModSellableStatus__FUiUib(15, 25, 1);
        GADGET_SetModSellableStatus__FUiUib(16, 28, 1);
        GADGET_SetModSellableStatus__FUiUib(16, 29, 1);
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x209, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A9960,
        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
    D_L01_003A9960.flags |= 0x840;
    D_L01_003A9960.autoScroll = 0;
    for (i = 0; i < D_L01_003A98F8.count; i++) {
        if (D_L01_003A98F8.items[i].kind == 2) {
            ICONMENU_SetCurrentSelectedItem__FP9tICONMENUUi(&D_L01_003A98F8, i);
            break;
        }
    }
    SCRNVENDOR_UpdateMoby__Fv();
    SCRNVENDOR_InitItemGeoInst__Fv();
}
