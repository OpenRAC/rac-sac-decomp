/* func_0015C788 -- 64 bytes.
 *
 * A function of the boot executable at 0x0015C788; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a size and its unit in the object. Returns 37 if the size is 0 or
 * the unit is not 1, 2, 4 or 8, otherwise 0.
 */

typedef struct System {
    char pad_000[0x97C];
    unsigned int size;
    unsigned int unit;
} System;

int func_0015C788(System *self, unsigned int size, unsigned int unit)
{
    if (!size) return 37;
    if (unit != 1 && unit != 2 && unit != 4 && unit != 8) return 37;
    self->size = size;
    self->unit = unit;
    return 0;
}
