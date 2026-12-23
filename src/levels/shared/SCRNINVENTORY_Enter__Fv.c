/* SCRNINVENTORY_Enter__Fv -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the inventory screen: loads the quick select slots and widgets of the
 * current character, shows the frame and resets the selection.
 */

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

struct InventoryState {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    char pad_08[0x8];
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    int item;                       /* 0x18 */
    int unk_1C;                     /* 0x1C */
    char pad_20[0x58];
    const unsigned int *widgets;    /* 0x78 */
    const unsigned int *slotWidgets;    /* 0x7C */
    char pad_80[0xC];
    unsigned char unk_8C;           /* 0x8C */
    char pad_8D[0x4B];
    int unk_D8;                     /* 0xD8 */
    int quickSelect[8];             /* 0xDC */
    tHUDCYCLEFX *slotCycle;         /* 0xFC */
    tHUDCYCLEFX *itemCycle;         /* 0x100 */
};

extern struct InventoryState D_L01_003AA0B8;
extern const unsigned int D_L01_00267138[];
extern const unsigned int D_L01_00267228[];
extern const unsigned int D_L01_002671B0[];
extern const unsigned int D_L01_00267270[];

extern unsigned int PAUSEMODE_GetPlayerType__Fv(void);
extern int *GLOBALVARS_GetQuickSelectData__Fv(void);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void SCRNINVENTORY_InitItemGeoInst__Fv(void);

void SCRNINVENTORY_Enter__Fv(void)
{
    switch (PAUSEMODE_GetPlayerType__Fv()) {
    case 1:
        {
            const int *quickSelect = GLOBALVARS_GetQuickSelectData__Fv();
            unsigned int i;

            for (i = 0; i < 8; i++) {
                D_L01_003AA0B8.quickSelect[i] = quickSelect[i];
            }
        }
        D_L01_003AA0B8.widgets = D_L01_00267138;
        D_L01_003AA0B8.slotWidgets = D_L01_00267228;
        break;
    case 0:
        {
            const int *quickSelect = GLOBALVARS_GetQuickSelectData__Fv();
            unsigned int i;

            for (i = 0; i < 8; i++) {
                D_L01_003AA0B8.quickSelect[i] = quickSelect[i];
            }
        }
        D_L01_003AA0B8.widgets = D_L01_002671B0;
        D_L01_003AA0B8.slotWidgets = D_L01_00267270;
        break;
    case 2:
        {
            unsigned int i;

            for (i = 0; i < 8; i++) {
                D_L01_003AA0B8.quickSelect[i] = 0;
            }
        }
        D_L01_003AA0B8.slotWidgets = D_L01_003AA0B8.widgets = 0;
        break;
    default:
        {
            unsigned int i;

            for (i = 0; i < 8; i++) {
                D_L01_003AA0B8.quickSelect[i] = 0;
            }
        }
        break;
    }

    HUD_SetWidgetVisibility__FUib(D_L01_003AA0B8.widgets[0], 1);
    HUD_SetWidgetVisibility__FUib(D_L01_003AA0B8.widgets[1], 1);
    D_L01_003AA0B8.unk_00 = 0;
    D_L01_003AA0B8.unk_04 = 1;
    D_L01_003AA0B8.unk_10 = -1;
    D_L01_003AA0B8.unk_14 = -1;
    D_L01_003AA0B8.item = 0;
    D_L01_003AA0B8.unk_1C = 0;
    D_L01_003AA0B8.unk_D8 = 0;
    D_L01_003AA0B8.unk_8C = 0;
    HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(D_L01_003AA0B8.itemCycle);
    HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(D_L01_003AA0B8.slotCycle);
    SCRNINVENTORY_InitItemGeoInst__Fv();
}
