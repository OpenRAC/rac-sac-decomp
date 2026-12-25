/* func_0019C878 -- 36 bytes.
 *
 * A function of the boot executable at 0x0019C878; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its one argument to the debugger interface call as request 0x21
 * and returns the result.
 */

extern int func_00191190(int cmd, void *arg);

int func_0019C878(int value) {
    int args[1];

    args[0] = value;
    return func_00191190(0x21, args);
}
