/* Forward the operation to the existing handler. */

extern void func_L01_180650(int, unsigned long long, void *);

void PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(int argument1, int *argument2)
{
    func_L01_180650(argument1, (long)(argument1 + 0xbc), argument2);
}
