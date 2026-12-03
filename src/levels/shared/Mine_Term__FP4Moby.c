/* Run the existing handlers in their original order. */

extern void MOBY_StopSound__FUi(int);
extern void Mine_KillElectricEffects__FP4Moby(int);

void Mine_Term__FP4Moby(int argument1)
{
    MOBY_StopSound__FUi((long)*(int *)(*(int *)(argument1 + 0x58) + 0x1d0));
    Mine_KillElectricEffects__FP4Moby(argument1);
}
