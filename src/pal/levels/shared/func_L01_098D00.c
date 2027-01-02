/* func_L01_098D00 -- 180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Refreshes the on or off text of three options of a pause menu from the global settings.
 */

typedef struct GlobalVars {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    char pad_14[0x4];
    int unk_18;                     /* 0x18 */
} GlobalVars;

typedef struct tPAUSEMENU {
    char pad_00[0xA4];
} tPAUSEMENU;

extern GlobalVars *pGV;
extern tPAUSEMENU D_L01_0025D3C0;
extern void PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(tPAUSEMENU *menu, unsigned int row, unsigned int column,
                                                     unsigned int text, int center);

void func_L01_098D00(void)
{
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(&D_L01_0025D3C0, 0, 1, pGV->unk_0C ? 0x6DB : 0x6DC, 0);
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(&D_L01_0025D3C0, 3, 1, pGV->unk_18 ? 0x6DB : 0x6DC, 0);
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(&D_L01_0025D3C0, 4, 1, pGV->unk_10 ? 0x6DB : 0x6DC, 0);
}
