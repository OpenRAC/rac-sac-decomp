/* func_001364C8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001364C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a channel handle and two vectors to func_0013BB00. Returns 37 for
 * a handle of 0.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern int func_0013BB00(unsigned int handle, const Vec3 *a, const Vec3 *b);

int func_001364C8(unsigned int handle, const Vec3 *a, const Vec3 *b)
{
    if (!handle) return 37;
    return func_0013BB00(handle, a, b);
}
