/* func_001365E8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001365E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013BD58 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern int func_0013BD58(unsigned int handle, const Vec3 *vector);

int func_001365E8(unsigned int handle, const Vec3 *vector)
{
    if (!handle) return 37;
    return func_0013BD58(handle, vector);
}
