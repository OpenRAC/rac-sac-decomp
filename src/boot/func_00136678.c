/* func_00136678 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136678; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its arguments on to func_0013BE40 and returns the result of that
 * call. Returns the error code 37 for the handle 0.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern int func_0013BE40(unsigned int handle, Vec3 **points, int *count);

int func_00136678(unsigned int handle, Vec3 **points, int *count)
{
    if (!handle) return 37;
    return func_0013BE40(handle, points, count);
}
