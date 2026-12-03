/* Forward the operation to the existing handler. */

extern void SetActiveState__12StateMachineP5State(int, int);

void Kingpin_FollowJack__FP4Moby(int argument1)
{
    SetActiveState__12StateMachineP5State (*(int *)(argument1 + 0x58) + 0xe8, (long)(*(int *)(argument1 + 0x58) + 0x134));
}
