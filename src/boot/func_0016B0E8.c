/* func_0016B0E8 -- 84 bytes.
 *
 * A function of the boot executable at 0x0016B0E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the thread of the object with func_0015CC48, then its semaphore, when
 * there is one, with func_0014A400. Returns 0 or the first error.
 */

typedef struct Output {
    char pad_000[0xF8];
    char thread[0x134];     /* 0x0F8 */
    void *semaphore;        /* 0x22C */
} Output;

extern int func_0014A400(void *semaphore);
extern int func_0015CC48(void *thread);

int func_0016B0E8(Output *self)
{
    int result;

    result = func_0015CC48(self->thread);
    if (result) return result;
    if (self->semaphore) {
        result = func_0014A400(self->semaphore);
        if (result) return result;
    }
    return 0;
}
