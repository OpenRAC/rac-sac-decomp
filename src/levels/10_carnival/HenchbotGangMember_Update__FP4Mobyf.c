/* Forward the operation to the existing handler. */

extern void Update__12StateMachinef(unsigned int, unsigned long long);

void HenchbotGangMember_Update__FP4Mobyf(int argument1, unsigned long long argument2)
{
    Update__12StateMachinef(*(int *)(argument1 + 0x58) + 8, argument2);
}
