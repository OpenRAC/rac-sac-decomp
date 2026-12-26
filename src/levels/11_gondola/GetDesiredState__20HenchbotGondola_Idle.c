/* Forward the operation to the existing handler. */

struct State;
extern struct State *HenchbotGondola_GetDesiredState__FP4Moby(int);

void GetDesiredState__20HenchbotGondola_Idle(int argument1)
{
    HenchbotGondola_GetDesiredState__FP4Moby(*(int *)(*(int *)(argument1 + 4) + 0x10));
}
