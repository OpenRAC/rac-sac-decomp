/* Arena_SetLevelToLoad__FUi -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the highest level the player can go to as the level to load; the
 * level passed in is not used.
 */

extern int GLOBALVARS_GetHighestLevelCanGoTo__Fv(void);
extern int D_L01_002541DC;

void Arena_SetLevelToLoad__FUi(unsigned int level)
{
    D_L01_002541DC = GLOBALVARS_GetHighestLevelCanGoTo__Fv();
}
