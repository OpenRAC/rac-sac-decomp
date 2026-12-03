/* Forward the operation to the existing handler. */

extern void SetActiveState__12StateMachineP5State(int, int);

void GCP_HideWeapon__FP6PLAYER(int argument1)
{
    SetActiveState__12StateMachineP5State(argument1 + 0xbc8, (long)(argument1 + 0xbdc));
}
