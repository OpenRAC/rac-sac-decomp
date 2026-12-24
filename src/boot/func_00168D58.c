/* func_00168D58 -- 36 bytes.
 *
 * A function of the boot executable at 0x00168D58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the flag bit 0x20 of a file object, as 0 or 1. Returns 0, or the error
 * code 37 without a result pointer.
 */

typedef struct File {
    char pad_000[0x184];
    int flags;                    /* 0x184 */
} File;

int func_00168D58(File *self, int *out)
{
    if (!out) {
        return 37;
    }
    *out = (self->flags >> 5) & 1;
    return 0;
}
