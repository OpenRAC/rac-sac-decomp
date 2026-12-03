/* Forward the operation to the existing handler. */

extern int HenchbotCarnival_GetDesiredState__FP4Moby(int);

int GetDesiredState__21HenchbotCarnival_Idle(int argument1)
{
    return HenchbotCarnival_GetDesiredState__FP4Moby(*(int *)(*(int *)(argument1 + 4) + 0x10));
}
