/* func_0016B0B8 -- 44 bytes.
 *
 * A function of the boot executable at 0x0016B0B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0014A498 on the semaphore of the object when there is one.
 * Returns 0.
 */

typedef struct Output {
    char pad_000[0x22C];
    void *semaphore;        /* 0x22C */
} Output;

extern int func_0014A498(void *semaphore, int flag);

int func_0016B0B8(Output *self)
{
    if (self->semaphore) func_0014A498(self->semaphore, 0);
    return 0;
}
