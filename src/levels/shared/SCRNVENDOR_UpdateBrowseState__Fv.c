/* SCRNVENDOR_UpdateBrowseState__Fv -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the browsing state of the vendor screen: moves through the menu, works out
 * the price of the selected item and whether it can be bought, and starts buying.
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

typedef struct ItemDef {
    char pad_00[0x24];
    unsigned int modPrice;      /* 0x24 */
    char pad_28[0x8];
    unsigned int price;         /* 0x30 */
    char pad_34[0x8];
    unsigned int ammoPrice;     /* 0x3C */
} ItemDef;

typedef struct GlobalVars {
    char pad_000[0xEC8];
    unsigned int bolts;         /* 0xEC8 */
} GlobalVars;

extern tICONMENU D_L01_003A98F8;
extern GlobalVars *pGV;
extern int D_L01_00265E48;
extern unsigned char D_L01_00265E4C;
extern unsigned int D_L01_00265E50;
extern int D_L01_00265E54;
extern unsigned char D_L01_00265E58;
extern unsigned char D_L01_00265E5B;

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern int ICONMENU_GetCurrentState__FP9tICONMENU(tICONMENU *menu);
extern int ICONMENU_Update__FP9tICONMENUUi(tICONMENU *menu, unsigned int buttons);
extern tICONMENU_NODE *ICONMENU_GetCurrentItemNode__FP9tICONMENU(tICONMENU *menu);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern int SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(const tICONMENU_NODE *node);
extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);

void SCRNVENDOR_UpdateBrowseState__Fv(void)
{
    unsigned int pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    unsigned int pressedNow = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x16C4);
    tICONMENU_NODE *node;

    if (pressed & 0x410) {
        D_L01_00265E48 = 3;
        return;
    }
    if (ICONMENU_GetCurrentState__FP9tICONMENU(&D_L01_003A98F8) == 1 && (pressed & 0x80) && D_L01_00265E4C) {
        node = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);
        HUDSOUND_Play__F9eHUDSOUND(1);
        D_L01_00265E54 = node->mod;
        D_L01_00265E48 = 5;
        return;
    }
    if (ICONMENU_Update__FP9tICONMENUUi(&D_L01_003A98F8, pressedNow) || D_L01_00265E5B) {
        D_L01_00265E5B = 0;
        node = ICONMENU_GetCurrentItemNode__FP9tICONMENU(&D_L01_003A98F8);
        if (node != 0) {
            if (SCRNVENDOR_IsMaxAmmoItem__FP14tICONMENU_NODE(node)) {
                D_L01_00265E50 = node->mod;
            } else if (SCRNVENDOR_IsAmmo__FP14tICONMENU_NODE(node)) {
                unsigned int price = GADGET_GetDataDef__FUi(node->gadget)->ammoPrice;

                if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 16)
                    price *= 10;
                D_L01_00265E50 = node->mod * price;
            } else if (SCRNVENDOR_IsWeaponMod__FP14tICONMENU_NODE(node)) {
                D_L01_00265E50 = GADGET_GetModDef__FUi(node->mod)->modPrice;
            } else {
                D_L01_00265E50 = GADGET_GetDataDef__FUi(node->gadget)->price;
            }
            if (pGV->bolts >= D_L01_00265E50 && D_L01_00265E58)
                D_L01_00265E4C = 1;
            else
                D_L01_00265E4C = 0;
        }
    }
}
