/* Forward the operation to the existing handler. */

extern void SetActiveState__12StateMachineP5State(int, int);

void DestroyMoby__11BalconyTrap(int argument1)
{
    SetActiveState__12StateMachineP5State(*(int *)(argument1 + 4), (long)*(int *)(argument1 + 0x14));
}
