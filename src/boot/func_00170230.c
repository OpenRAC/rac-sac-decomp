/* func_00170230 -- 104 bytes.
 *
 * A function of the boot executable at 0x00170230; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills the whole length of the attached sound through func_0016F858 and
 * clears flag 0x10. Result 22 of the fill counts as success; any other error
 * is returned and leaves the flag alone. Returns 0 otherwise.
 */

typedef struct Stream {
    char pad_000[0x24];
    unsigned int length;  /* 0x024 */
    char pad_028[0x10];
    unsigned int flags;   /* 0x038 */
    char pad_03C[0x10C];
    struct Stream *sound; /* 0x148 */
} Stream;

extern int func_0016F858(Stream *self, unsigned int offset, unsigned int length,
                         unsigned int *done, int field_140);

int func_00170230(Stream *self)
{
    if (self->sound) {
        int result = func_0016F858(self, 0, self->sound->length, 0, 0);

        if (result && result != 22) {
            return result;
        }
    }
    self->flags &= ~0x10;
    return 0;
}
