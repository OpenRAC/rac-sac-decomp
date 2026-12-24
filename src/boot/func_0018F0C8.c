/* func_0018F0C8 -- 92 bytes.
 *
 * A function of the boot executable at 0x0018F0C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the end of the heap and passes the error number on to the reentrancy
 * record when the call fails. It follows
 * newlib libc/reent/sbrkr.c.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_sbrk_r.c.
 */

extern int D_0028F040;
struct _reent { int _errno; };
extern char *func_00191460(int incr);

char * func_0018F0C8(struct _reent *ptr, int incr)
{
    char * r;
    D_0028F040 = 0;
    r = func_00191460(incr);
    if (r == (char *)-1) {
        if (D_0028F040 != 0) {
            ptr->_errno = D_0028F040;
        }
    }
    return r;
}
