/* func_001698C0 -- 56 bytes.
 *
 * A function of the boot executable at 0x001698C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the handle at 0x19C to func_00149C98 when it is set, then clears it.
 * Returns the result of that call, or 0 without a handle.
 */

typedef struct Object {
    char pad_00[0x19C];
    void *handle;               /* 0x19C */
} Object;

extern int func_00149C98(void *handle);

int func_001698C0(Object *self)
{
    int result;

    if (!self->handle) {
        return 0;
    }
    result = func_00149C98(self->handle);
    self->handle = 0;
    return result;
}
