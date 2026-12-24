/* func_00170D28 -- 32 bytes.
 *
 * A function of the boot executable at 0x00170D28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00172718 with its own four arguments, ignores the result and
 * returns 0.
 */

extern int func_00172718(void *self, int second, int third, int fourth);

int func_00170D28(void *self, int second, int third, int fourth)
{
    func_00172718(self, second, third, fourth);
    return 0;
}
