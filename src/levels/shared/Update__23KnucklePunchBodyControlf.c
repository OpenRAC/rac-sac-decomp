/* Forward the operation to the existing handler. */

extern void CLANK_UpdateOnGround__FP5CLANK(unsigned long long);

void Update__23KnucklePunchBodyControlf(int argument1)
{
    CLANK_UpdateOnGround__FP5CLANK((long)*(int *)(*(int *)(argument1 + 4) + 0x10));
}
