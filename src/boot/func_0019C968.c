/* func_0019C968 -- 36 bytes.
 *
 * A function of the boot executable at 0x0019C968; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its one argument to the debugger interface call as request -9 and
 * returns the result.
 */

extern int func_00191190(int cmd, void *arg);

int func_0019C968(int id) {
    int args[1];

    args[0] = id;
    return func_00191190(-9, args);
}
