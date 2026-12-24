/* func_001527B0 -- 64 bytes.
 *
 * A function of the boot executable at 0x001527B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a lower and an upper value in the object. Returns 37 when one of
 * them is negative or the upper one is below the lower one, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x64];
    float low;    /* 0x64 */
    float high;   /* 0x68 */
} Object;

int func_001527B0(Object *self, float low, float high)
{
    if (low < 0.0f || high < 0.0f || high < low) return 37;
    self->low = low;
    self->high = high;
    return 0;
}
