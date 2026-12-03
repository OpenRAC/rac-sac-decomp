/* Forward the operation to the existing handler. */

extern void func_L01_1507D8(int);

void func_L01_1507F8(int argument1)
{
    func_L01_1507D8(*(int *)(argument1 + 0x2c));
}
