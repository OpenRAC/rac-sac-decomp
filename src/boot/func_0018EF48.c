/* func_0018EF48 -- 92 bytes.
 *
 * A function of the boot executable at 0x0018EF48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the status of a file descriptor and passes the error number on to the
 * reentrancy record when the call fails. It follows
 * newlib libc/reent/fstatr.c.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_fstat_r.c.
 */

extern int D_0028F040;
struct _reent { int _errno; };
extern int func_00191518(int fd, void *st);

int func_0018EF48(struct _reent *ptr, int fd, void *st)
{
    int r;
    D_0028F040 = 0;
    r = func_00191518(fd, st);
    if (r == (int)-1) {
        if (D_0028F040 != 0) {
            ptr->_errno = D_0028F040;
        }
    }
    return r;
}
