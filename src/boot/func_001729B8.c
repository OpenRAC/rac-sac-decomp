/* func_001729B8 -- 68 bytes.
 *
 * A function of the boot executable at 0x001729B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a start and a length in the object if the range lies inside the
 * length of the attached sound (+0x24) and returns 0. Returns 37 if there
 * is no sound or the range does not fit.
 */

struct Sound {
    char pad_00[0x24];
    unsigned int length;        /* 0x24 */
};

struct Object {
    char pad_00[0x14];
    struct Sound *sound;        /* 0x14 */
    char pad_18[0x1C];
    unsigned int start;         /* 0x34 */
    unsigned int length;        /* 0x38 */
};

int func_001729B8(struct Object *self, unsigned int start, unsigned int length)
{
    if (self->sound == 0 || start >= self->sound->length)
        return 37;
    if (start + length > self->sound->length)
        return 37;
    self->start = start;
    self->length = length;
    return 0;
}
