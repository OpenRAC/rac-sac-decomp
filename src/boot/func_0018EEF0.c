/* func_0018EEF0 -- 88 bytes.
 *
 * A function of the boot executable at 0x0018EEF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a file descriptor and passes the error number on to the reentrancy
 * record when the call fails. It follows
 * newlib libc/reent/closer.c.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_close_r.c.
 */

extern int D_0028F040;
struct _reent { int _errno; };
extern int func_00191448(int fd);

int func_0018EEF0(struct _reent *ptr, int fd)
{
    int r;
    D_0028F040 = 0;
    r = func_00191448(fd);
    if (r == (int)-1) {
        if (D_0028F040 != 0) {
            ptr->_errno = D_0028F040;
        }
    }
    return r;
}
