/* func_0015CFD0 -- 40 bytes.
 *
 * A function of the boot executable at 0x0015CFD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the handle at 0x114 and the second argument to func_0014A498 when
 * there is a handle and returns its result, or 0 when there is none.
 */

typedef struct Thread {
    char pad_000[0x114];
    void *unk_114; /* 0x114 */
} Thread;

extern int func_0014A498(void *handle, int flag);

int func_0015CFD0(Thread *self, int flag)
{
    if (self->unk_114) return func_0014A498(self->unk_114, flag);
    return 0;
}
