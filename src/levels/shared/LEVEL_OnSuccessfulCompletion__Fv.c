/* LEVEL_OnSuccessfulCompletion__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs once when the level is won: lowers the count of player deaths and, on
 * levels 1 and 2, sets that level's bit in global flag 0xAD.
 */

extern unsigned char D_L01_0031AAD0;
extern int G_levelId;

extern void GLOBALVARS_ReducePlayerDeaths__Fv(void);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void LEVEL_OnSuccessfulCompletion__Fv(void)
{
    if (D_L01_0031AAD0 == 0) {
        D_L01_0031AAD0 = 1;
        GLOBALVARS_ReducePlayerDeaths__Fv();
        switch (G_levelId) {
        case 1:
            GLOBAL_SetFlagBit__FUiUcUc(0xAD, 1, 2);
            break;
        case 2:
            GLOBAL_SetFlagBit__FUiUcUc(0xAD, 1, 3);
            break;
        }
    }
}
