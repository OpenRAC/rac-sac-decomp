/* func_0019C910 -- 48 bytes.
 *
 * A function of the boot executable at 0x0019C910; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Hands an id and an option byte, sign extended to a word, to the debugger
 * interface call as request -7. sceDeci2ReqSend builds the same block for
 * request 3.
 */

extern int func_00191190(int cmd, void *arg);

int func_0019C910(int id, int opt) {
    int args[2];

    args[0] = id;
    args[1] = (signed char)opt;
    return func_00191190(-7, args);
}
