/* func_00168CF8 -- 48 bytes.
 *
 * A function of the boot executable at 0x00168CF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets or clears the flag bit 0x8 of a file object and returns 0.
 */

typedef struct File {
    char pad_000[0x184];
    unsigned int flags;           /* 0x184 */
} File;

int func_00168CF8(File *self, int enabled)
{
    if (enabled) {
        self->flags |= 8;
    } else {
        self->flags &= ~8;
    }
    return 0;
}
