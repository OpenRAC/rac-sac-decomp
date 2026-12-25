/* UpdateMissionTypeList__FUi -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the menu of mission types from the types that are available, colours
 * the type of the current stage differently and returns the number of entries.
 * The results of HUD_GetBoundingBox and of the PAUSEMENU calls are not used,
 * except for PAUSEMENU_GetItemNode.
 */

typedef struct tPAUSEMENU {
    void **items;                   /* 0x00 */
    unsigned int numItems;          /* 0x04 */
    char pad_08[0xC];
    unsigned int flags;             /* 0x14 */
    char pad_18[8];
    int unk_20;                     /* 0x20 */
    char pad_24[0x54];
    int unk_78;                     /* 0x78 */
    unsigned int unk_7C;            /* 0x7C */
} tPAUSEMENU;

typedef struct Stage {
    char pad_00[0x38];
    unsigned int mission;           /* 0x38 */
    unsigned int stage;             /* 0x3C */
} Stage;

typedef struct ItemNode {
    char pad_00[0xD0];
    unsigned int value;             /* 0xD0 */
} ItemNode;

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

extern char D_L01_0025EF20[];
extern tPAUSEMENU D_L01_003A6350;
extern unsigned int D_L01_0025EE60[];
extern unsigned int D_L01_0025EE48[];
extern unsigned int D_L01_0025EE30[];
extern Stage *D_L01_0025EF00;

extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(tPAUSEMENU *menu, char *buffer,
                                                                unsigned int size,
                                                                unsigned int flags);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box,
                                                        float time);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top,
                                                         short right, short bottom);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int box,
                                                         unsigned int selectedBox);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu,
                                                                         unsigned int top,
                                                                         unsigned int bottom);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active,
                                                                      int shown);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(
    tPAUSEMENU *menu, unsigned int text, unsigned int value, unsigned int icon, unsigned int x,
    unsigned int y, int wrap, unsigned int font, unsigned int color);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern ItemNode *PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int index);
extern int PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(
    tPAUSEMENU *menu, unsigned int index, unsigned int normal, unsigned int selected,
    unsigned int disabled, unsigned int unk);

int UpdateMissionTypeList__FUi(unsigned int available)
{
    HUD_BoundingBox16 box;
    int count = 0;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(&D_L01_003A6350, D_L01_0025EF20, 0xC00, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xDA, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A6350, box.left, box.top, box.right,
                                                  box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A6350, 0xDB, 0);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A6350, 0x40602020,
                                                                  0xFFB07050);
    D_L01_003A6350.unk_7C = 0xFFFF6060;
    D_L01_003A6350.unk_78 = 0;
    D_L01_003A6350.unk_20 = 0;
    {
        unsigned int i;

        for (i = 0; i < 5; i++) {
            PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A6350, 1, 1);
            if (available & (1 << i)) {
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A6350, D_L01_0025EE60[i],
                                                                 D_L01_0025EE60[i], D_L01_0025EE48[i],
                                                                 D_L01_0025EE30[i], 0, 0, 0,
                                                                 0xFFFFFFFF);
                count++;
            }
        }
    }
    D_L01_003A6350.flags |= 0x34;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A6350);
    {
        unsigned int i;

        for (i = 0; i < D_L01_003A6350.numItems; i++) {
            Stage *current = D_L01_0025EF00;

            if (current != 0
                && current->mission == PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(&D_L01_003A6350, i)->value)
                PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(&D_L01_003A6350, i, 0xFF0080FF,
                                                                    0xFF0080FF, 0xFF808080, 0);
            else
                PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(&D_L01_003A6350, i, 0xFFFFFFFF,
                                                                    0xFFFFFFFF, 0xFF808080, 0);
        }
    }
    return count;
}
