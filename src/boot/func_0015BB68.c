/* func_0015BB68 -- 24 bytes.
 *
 * A function of the boot executable at 0x0015BB68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores four words in the object, at 0x95C to 0x968, and returns 0.
 */

typedef struct System {
    char pad_000[0x95C];
    int unk_95C;
    int unk_960;
    int unk_964;
    int unk_968;
} System;

int func_0015BB68(System *self, int a, int b, int c, int d)
{
    self->unk_95C = a;
    self->unk_960 = b;
    self->unk_964 = c;
    self->unk_968 = d;
    return 0;
}
