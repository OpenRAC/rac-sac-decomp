/* Run the existing handlers in their original order. */

extern int GetWidth__17HUD_BoundingBox16(void *);
extern int HUD_PrintHelpLineLeft__FPCUiUiUiPfUi(void *, unsigned int, unsigned int, void *, int);

int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(int *argument1, int *argument2, float *argument3)
{
    int value1;
    int value2;

    value2 = GetWidth__17HUD_BoundingBox16(argument2);
    value1 = HUD_PrintHelpLineLeft__FPCUiUiUiPfUi(argument1,argument2[3],(long)value2,argument3,*argument2);
    return value1;
}
