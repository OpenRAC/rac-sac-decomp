/* GLOBALVARS_CheckAllAlienCodeBeenFound__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compares the total and found alien code counts for indices 1 to 30 and
 * returns 0 as soon as one index has fewer found than total, else 1.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0283E8.c.
 */

extern unsigned int GLOBALVARS_GetTotalAlienCodeCount__FUi(unsigned int i);
extern unsigned int GLOBALVARS_GetFoundAlienCodeCount__FUi(unsigned int i);

int GLOBALVARS_CheckAllAlienCodeBeenFound__Fv(void)
{
    unsigned int i;
    unsigned int total;

    i = 1;
    do {
        total = GLOBALVARS_GetTotalAlienCodeCount__FUi(i);
        if (total != GLOBALVARS_GetFoundAlienCodeCount__FUi(i)) {
            return 0;
        }
        i++;
    } while (i < 31);
    return 1;
}
