/* HUD_PrintHelpLineLeft__FPPCcP17HUD_BoundingBox16Pf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf.c, the same routine.
 */

extern int GetWidth__17HUD_BoundingBox16(void *);
extern int HUD_PrintHelpLineLeft__FPPCcUiUiPfUi(void *, unsigned int, unsigned int, void *, int);

int HUD_PrintHelpLineLeft__FPPCcP17HUD_BoundingBox16Pf(int *argument1, int *argument2, float *argument3)
{
    int value1;
    int value2;

    value2 = GetWidth__17HUD_BoundingBox16(argument2);
    value1 = HUD_PrintHelpLineLeft__FPPCcUiUiPfUi(argument1,argument2[3],value2,argument3,*argument2);
    return value1;
}
