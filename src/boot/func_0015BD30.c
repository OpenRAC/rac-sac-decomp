/* func_0015BD30 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015BD30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the word at 0x500 of the object to the given place and returns 0,
 * or returns 37 when there is no place for it.
 */

typedef struct System {
    char pad_000[0x500];
    int unk_500;
} System;

int func_0015BD30(System *self, int *value)
{
    if (!value) return 37;
    *value = self->unk_500;
    return 0;
}
