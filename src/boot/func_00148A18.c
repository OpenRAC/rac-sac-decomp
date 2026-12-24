/* func_00148A18 -- 28 bytes.
 *
 * A function of the boot executable at 0x00148A18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the result of func_00148408 with 1 as its second argument.
 */

extern int func_00148408(void *self, int arg1);

int func_00148A18(void *self)
{
    return func_00148408(self, 1);
}
