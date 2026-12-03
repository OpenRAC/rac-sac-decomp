/* Forward the operation to the existing handler. */

extern unsigned int func_00199EF0(void *, void *, void *, unsigned int);

unsigned int func_00199FF8(void *argument1, void *argument2, void *argument3)
{
    return func_00199EF0(argument1, argument2, argument3, 1U);
}
