/* func_00199BB8 -- 144 bytes.
 *
 * A function of the boot executable at 0x00199BB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends one word to the module-load server of the IOP with request 10 and
 * returns the word of its answer, or a client error code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifUnloadModule.c.
 */

extern int func_001994B0(void);
extern int func_001995B0(void);
extern int func_00194BF8(void *client, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end_func, void *end_data);
extern int D_00293200[];
extern char D_00293400[];

int func_00199BB8(int id) {
    if (func_001994B0() < 0) return 0xFFFF0000;
    if (func_001995B0() != 0) return 0xFFFEFFFC;
    D_00293200[0] = id;
    if (func_00194BF8(D_00293400, 10, 0, D_00293200, 4, D_00293200, 4, 0, 0) < 0) return 0xFFFEFFFF;
    return D_00293200[0];
}
