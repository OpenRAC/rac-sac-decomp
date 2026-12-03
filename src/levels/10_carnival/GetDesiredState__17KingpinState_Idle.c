/* Forward the operation to the existing handler. */

extern int Kingpin_GetDesiredState__FP4Moby(int);

int GetDesiredState__17KingpinState_Idle(int argument1)
{
    return Kingpin_GetDesiredState__FP4Moby(*(int *)(*(int *)(argument1 + 4) + 0x10));
}
