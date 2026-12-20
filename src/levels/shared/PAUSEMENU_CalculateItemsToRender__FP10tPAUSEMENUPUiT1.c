/* PAUSEMENU_CalculateItemsToRender__FP10tPAUSEMENUPUiT1 -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B9D20.c (commit 3470a58cb).
 */

extern int PAUSEMENU_IndividualItemHeight__FP10tPAUSEMENU(char *state);

void PAUSEMENU_CalculateItemsToRender__FP10tPAUSEMENUPUiT1(char *state, int *start, int *end)
{
    int value;
    int limit;
    int maximum;
    int lo;

    if ((*(unsigned int *)(state + 0x14) & 2) == 0) {
        *start = 0;
        *end = *(int *)(state + 4);
        return;
    }

    value = *(int *)(state + 0x68) / PAUSEMENU_IndividualItemHeight__FP10tPAUSEMENU(state);
    limit = value + *(int *)(state + 0x74);
    lo = 0;
    if (value >= 0) {
        lo = value;
    }
    maximum = *(int *)(state + 4);
    if (limit <= maximum) {
        maximum = limit;
    }
    *start = lo;
    *end = maximum;
}
