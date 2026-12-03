/* Adapted from OpenRAC/rac2-decomp b56f1b617125, src/core/0011ED08.c.
 * The source is distributed under GPL-3.0, retaining upstream notices. */

extern int func_00199678(int arg0, int arg1, int arg2, void *arg3);

/* rac1-decomp src/core/0011CCE0.c: func_0011D078 */
/* Loads an IOP module from a buffer when the caller does not need the extra result value. */
int func_00199C48(int module_addr, int arg_len, int args) {
    char buf[0x10];
    return func_00199678(module_addr, arg_len, args, buf);
}
