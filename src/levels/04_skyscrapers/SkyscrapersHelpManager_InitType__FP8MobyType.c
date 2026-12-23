/* SkyscrapersHelpManager_InitType__FP8MobyType -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enables the help of the level unless the flag of its first visit is set.
 */

struct MobyType;

extern int G_levelId;
extern unsigned char D_L04_0033B02E;
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

void SkyscrapersHelpManager_InitType__FP8MobyType(struct MobyType *type)
{
    if (G_levelId == 4 && !GLOBAL_GetFlagBit__FUiUc(25, 1))
        D_L04_0033B02E = 1;
}
