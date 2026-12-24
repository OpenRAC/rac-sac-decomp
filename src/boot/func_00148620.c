/* func_00148620 -- 40 bytes.
 *
 * A function of the boot executable at 0x00148620; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores 1 or 0 for one numbered bit of the 16-bit mask at offset 0x24.
 * Returns 0.
 */

typedef struct Object {
    char pad_00[0x24];
    unsigned short mask; /* 0x24 */
} Object;

int func_00148620(Object *self, int bit, int *on)
{
    if (self->mask & (1 << bit)) *on = 1;
    else *on = 0;
    return 0;
}
