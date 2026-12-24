/* func_0014A498 -- 68 bytes.
 *
 * A function of the boot executable at 0x0014A498; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the first word of the object to func_00190D90 when the second
 * argument is set, otherwise to func_00190D80, and returns 0. Returns 37
 * without an object.
 */

extern int func_00190D80(int id);
extern int func_00190D90(int id);

int func_0014A498(int *self, int flag)
{
    if (!self) return 37;
    if (flag) func_00190D90(*self);
    else func_00190D80(*self);
    return 0;
}
