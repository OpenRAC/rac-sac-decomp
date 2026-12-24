/* func_0013BDF0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013BDF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes an array of vectors and a number to func_00144810 for the channel of
 * a handle. When the handle is not valid, returns the error code instead.
 */

typedef struct Vector3 {
    float x;
    float y;
    float z;
} Vector3;

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00144810(void *channel, Vector3 *points, int count);

int func_0013BDF0(unsigned int handle, Vector3 *points, int count)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) return result;
    return func_00144810(channel, points, count);
}
