/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/shared/LEVEL_01_0BCBA0.c
 */

/* LEVEL_01:0x0BCBA0 -- pops the last word of a list into the output slot; returns 1 on success. */
typedef struct List { int items[8]; int count; } List;
int Pop__t5Stack2Z18ePAUSEMODE_SCREENSUi8P18ePAUSEMODE_SCREENS(List *list, int *output)
{
    if (list->count == 0) {
        return 0;
    }
    if (output == 0) {
        return 0;
    }
    list->count--;
    *output = list->items[list->count];
    return 1;
}
