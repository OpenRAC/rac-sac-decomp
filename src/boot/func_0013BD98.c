/* func_0013BD98 -- 84 bytes.
 *
 * A function of the boot executable at 0x0013BD98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a vector with func_001447C0 for the channel of a handle. When the
 * handle is not valid, sets the vector, if it was asked for, to 0 and returns
 * the error code.
 */

typedef struct Vector3 {
    float x;
    float y;
    float z;
} Vector3;

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001447C0(void *channel, Vector3 *a);

int func_0013BD98(unsigned int handle, Vector3 *a)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (a) a->x = a->y = a->z = 0.0f;
        return result;
    }
    return func_001447C0(channel, a);
}
