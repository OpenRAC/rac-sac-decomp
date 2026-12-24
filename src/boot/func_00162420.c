/* func_00162420 -- 52 bytes.
 *
 * A function of the boot executable at 0x00162420; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Two functions: the first returns 1; the second, at 0x00162428, calls a
 * routine on the object's first field, then clears its field at 0x04.
 */

typedef struct LockGuard {
    void *lock;             /* 0x00 */
    int entered;            /* 0x04 */
} LockGuard;

extern int func_0014A2C0(void *lock);

int func_00162420(void)
{
    return 1;
}

void func_00162428(LockGuard *self)
{
    func_0014A2C0(self->lock);
    self->entered = 0;
}
