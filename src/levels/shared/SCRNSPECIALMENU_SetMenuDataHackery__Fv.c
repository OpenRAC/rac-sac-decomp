/* SCRNSPECIALMENU_SetMenuDataHackery__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two adjacent flag bytes in both entries of the special menu.
 */

struct SpecialMenuItem {
    char pad_00[0xCC];
    unsigned char unk_CC;           /* 0xCC */
    unsigned char unk_CD;           /* 0xCD */
};

extern struct SpecialMenuItem D_L01_00263C38;
extern struct SpecialMenuItem D_L01_00263B50;

void SCRNSPECIALMENU_SetMenuDataHackery__Fv(void)
{
    D_L01_00263C38.unk_CC = 0;
    D_L01_00263B50.unk_CC = 0;
    D_L01_00263C38.unk_CD = 0;
    D_L01_00263B50.unk_CD = 0;
}
