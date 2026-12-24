/* func_001364F8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001364F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and the places for two vectors to func_0013BB50.
 * Returns 37 for a handle of 0.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern int func_0013BB50(unsigned int handle, Vec3 *a, Vec3 *b);

int func_001364F8(unsigned int handle, Vec3 *a, Vec3 *b)
{
    if (!handle) return 37;
    return func_0013BB50(handle, a, b);
}
