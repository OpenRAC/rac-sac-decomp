/* func_0015BA48 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015BA48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the word at 0x8A4 of the object to the given place and returns 0,
 * or returns 37 when there is no place for it.
 */

typedef struct System {
    char pad_000[0x8A4];
    int unk_8A4;
} System;

int func_0015BA48(System *self, int *value)
{
    if (!value) return 37;
    *value = self->unk_8A4;
    return 0;
}
