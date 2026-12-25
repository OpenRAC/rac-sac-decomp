/* func_0019C7C8 -- 36 bytes.
 *
 * A function of the boot executable at 0x0019C7C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its one argument to the debugger interface call as request 2 and
 * returns the result.
 */

extern int func_00191190(int cmd, void *arg);

int func_0019C7C8(int id) {
    int args[1];

    args[0] = id;
    return func_00191190(2, args);
}
