/* Run the existing handlers in their original order. */

extern void SetActiveState__12StateMachineP5State(int, int);
extern unsigned int GetDesiredSubState__16StrafeController(int);

void Begin__16StrafeController(int argument1)
{
    int value1;

    value1 = GetDesiredSubState__16StrafeController(argument1);
    SetActiveState__12StateMachineP5State(*(int *)(argument1 + 4),(long)value1);
}
