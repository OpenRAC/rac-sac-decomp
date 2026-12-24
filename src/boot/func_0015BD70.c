/* func_0015BD70 -- 76 bytes.
 *
 * A function of the boot executable at 0x0015BD70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores three factors in a system. Returns 0, or 37 when the first or the
 * third is negative or the second is not above 0.
 */

typedef struct System {
    char pad_000[0x6FC];
    float unk_6FC;
    float unk_700;
    float unk_704;
} System;

int func_0015BD70(System *self, float a, float b, float c)
{
    if (a < 0.0f) return 37;
    if (b <= 0.0f) return 37;
    if (c < 0.0f) return 37;
    self->unk_704 = a;
    self->unk_6FC = b;
    self->unk_700 = c;
    return 0;
}
