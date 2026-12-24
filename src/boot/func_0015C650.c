/* func_0015C650 -- 60 bytes.
 *
 * A function of the boot executable at 0x0015C650; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0014BE10 with the address of offset 0xA88 of the object and the
 * settings. Returns its result, 37 without settings or 70 if their first
 * word is 4 or more.
 */

typedef struct System {
    char pad_000[0xA88];
    char field_A88[4];
} System;

extern int func_0014BE10(void *self, unsigned int *settings);

int func_0015C650(System *self, unsigned int *settings)
{
    if (!settings) return 37;
    if (*settings >= 4) return 70;
    return func_0014BE10(self->field_A88, settings);
}
