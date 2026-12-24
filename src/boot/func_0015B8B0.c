/* func_0015B8B0 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015B8B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the word at 0x50C of the object to the given place and returns 0,
 * or returns 37 when there is no place for it.
 */

typedef struct System {
    char pad_000[0x50C];
    int unk_50C;
} System;

int func_0015B8B0(System *self, int *value)
{
    if (!value) return 37;
    *value = self->unk_50C;
    return 0;
}
