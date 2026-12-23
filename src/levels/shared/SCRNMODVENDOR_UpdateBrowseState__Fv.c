/* SCRNMODVENDOR_UpdateBrowseState__Fv -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the player browse the mod vendor: works out the price of the selected mod and
 * whether it can be bought, then handles leaving, buying and moving through the menu.
 */

struct GADGET_Data;

typedef struct tICONHORMENU {
    char pad_00[0x14];
    unsigned int mode;                       /* 0x14 */
} tICONHORMENU;

typedef struct VendorItem {
    char pad_00[0x24];
    unsigned int gadget;            /* 0x24 */
    char pad_28[0xC];
    unsigned int prices[3];         /* 0x34 */
} VendorItem;

typedef struct GlobalVars {
    char pad_000[0xEC8];
    unsigned int bolts;             /* 0xEC8 */
} GlobalVars;

extern tICONHORMENU D_L01_003A9A48;
extern unsigned int D_L01_00266F8C;
extern unsigned char D_L01_00266F90;
extern unsigned char D_L01_00266F88;
extern int D_L01_00266F84;
extern int D_L01_002670A4;
extern GlobalVars *pGV;

extern VendorItem *ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(tICONHORMENU *menu);
extern int ICONHORMENU_GetCurrentState__FP12tICONHORMENU(tICONHORMENU *menu);
extern void ICONHORMENU_Update__FP12tICONHORMENUUiUi(tICONHORMENU *menu, unsigned int held, unsigned int pressed);
extern struct GADGET_Data *GADGET_GetDataDef__FUi(unsigned int gadget);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

void SCRNMODVENDOR_UpdateBrowseState__Fv(void)
{
    VendorItem *item = ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(&D_L01_003A9A48);
    unsigned int pressed;
    unsigned int held;

    if (item != 0 && GADGET_GetDataDef__FUi(item->gadget) != 0) {
        switch (D_L01_003A9A48.mode) {
        case 0:
            D_L01_00266F8C = item->prices[0];
            break;
        case 1:
            D_L01_00266F8C = item->prices[1];
            break;
        case 2:
            D_L01_00266F8C = item->prices[2];
            break;
        default:
            D_L01_00266F8C = 0;
            break;
        }
    }
    if (pGV->bolts >= D_L01_00266F8C && D_L01_00266F90) {
        D_L01_00266F88 = 1;
    } else {
        D_L01_00266F88 = 0;
    }
    pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    held = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x16C4);
    if (pressed & 0x410) {
        D_L01_00266F84 = 3;
    } else if (ICONHORMENU_GetCurrentState__FP12tICONHORMENU(&D_L01_003A9A48) == 1 && (pressed & 0x80)
               && D_L01_00266F88) {
        HUDSOUND_Play__F9eHUDSOUND(1);
        D_L01_002670A4 = 1;
    } else {
        ICONHORMENU_Update__FP12tICONHORMENUUiUi(&D_L01_003A9A48, held, pressed);
    }
}
