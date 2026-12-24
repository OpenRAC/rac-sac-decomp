/* func_0015B8D0 -- 80 bytes.
 *
 * A function of the boot executable at 0x0015B8D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores four numbers in a system, at 0x8A8 to 0x8B4. Returns 0, 32
 * once the system is initialised, or 37 when one of them is negative.
 */

typedef struct System {
    char pad_000[0x10];
    int initialised;
    char pad_014[0x894];
    int unk_8A8[4];
} System;

int func_0015B8D0(System *self, int a, int b, int c, int d)
{
    if (self->initialised) return 32;
    if (a < 0 || b < 0 || c < 0 || d < 0) return 37;
    self->unk_8A8[0] = a;
    self->unk_8A8[1] = b;
    self->unk_8A8[2] = c;
    self->unk_8A8[3] = d;
    return 0;
}
