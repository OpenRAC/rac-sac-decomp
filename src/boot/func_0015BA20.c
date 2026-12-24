/* func_0015BA20 -- 40 bytes.
 *
 * A function of the boot executable at 0x0015BA20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a count that must not be negative at 0x8A4 of a system. Returns 0,
 * 37 for a negative one, or 32 once the system is initialised.
 */

typedef struct System {
    char pad_000[0x10];
    int initialised;
    char pad_014[0x890];
    int unk_8A4;
} System;

int func_0015BA20(System *self, int count)
{
    if (count < 0) return 37;
    if (self->initialised) return 32;
    self->unk_8A4 = count;
    return 0;
}
