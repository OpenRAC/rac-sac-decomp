/* SCRNCHEATS_UpdateListData__Fv -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D6518.c.
 *
 * Rebuilds the cheat list menu: sets up the menu's limits, boxes and colours,
 * then adds each cheat entry that is not the current selection and that can
 * be reached, before ending the item list and flagging the menu.
 */
typedef struct {
    char pad_00[0x14];
    unsigned int flags_14;
} tPAUSEMENU;

typedef struct {
    unsigned int a;
    unsigned int b;
} Pair;

typedef struct {
    char pad_00[0xECC];
    unsigned int ecc_ECC;
} GlobalVarsLite;

extern tPAUSEMENU D_L01_003AA520;
extern char D_L01_00268370[];
extern short D_L01_002A10D8[];
extern Pair D_L01_0026A378[];
extern unsigned char D_L01_0026A370;
extern GlobalVarsLite *pGV;

extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(tPAUSEMENU *p, char *s, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *p, short a, short b, short c, short d);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *p, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *p, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *p, unsigned char a, unsigned char b);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(tPAUSEMENU *p, unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned char f, unsigned int g, unsigned int h);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *p);
extern int GLOBALVARS_CanGoToLevel__FUi(unsigned int level);

void SCRNCHEATS_UpdateListData__Fv(void)
{
    unsigned int i;
    Pair *pp;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(&D_L01_003AA520, D_L01_00268370, 0x2000, 0);
    i = 0;
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003AA520, D_L01_002A10D8[0], D_L01_002A10D8[2], D_L01_002A10D8[4], D_L01_002A10D8[6]);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003AA520, 0xC4, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003AA520, 0x40602020, 0xFFB07050);
    pp = D_L01_0026A378;
    do {
        if (D_L01_0026A370 == 0 || (pGV->ecc_ECC != pp->b && GLOBALVARS_CanGoToLevel__FUi(pp->b) != 0)) {
            PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003AA520, 1, 1);
            PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003AA520, pp->a, pp->b, 0, 0, 0, 1, 0, 0xFFFFFFFF);
        }
        pp++;
        i++;
    } while (i < 30);
    D_L01_003AA520.flags_14 |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003AA520);
}
