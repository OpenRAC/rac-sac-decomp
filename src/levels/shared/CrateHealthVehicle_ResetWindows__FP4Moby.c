/* Run the existing handlers in their original order. */

extern int FX_GetOneFrameMemory__FUi(int);
extern int FX_GetTwoFrameMemory__FUi(int);

int CrateHealthVehicle_ResetWindows__FP4Moby(void)
{
    int value1;

    FX_GetOneFrameMemory__FUi(0x20);
    FX_GetOneFrameMemory__FUi(0x80);
    value1 = FX_GetTwoFrameMemory__FUi(0x240);
    return value1;
}
