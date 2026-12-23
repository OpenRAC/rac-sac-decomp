/* func_FE_03EB10 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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
extern tPAUSEMENU D_FE_00107D10;
extern void PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(tPAUSEMENU *menu, unsigned int row, unsigned int column,
                                                     unsigned int text, int center);

void func_FE_03EB10(void)
{
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(&D_FE_00107D10, 0, 1, pGV->unk_0C ? 0x2A2 : 0x2A3, 0);
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(&D_FE_00107D10, 3, 1, pGV->unk_18 ? 0x2A2 : 0x2A3, 0);
    PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(&D_FE_00107D10, 4, 1, pGV->unk_10 ? 0x2A2 : 0x2A3, 0);
}
