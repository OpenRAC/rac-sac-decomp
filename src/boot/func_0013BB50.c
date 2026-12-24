/* func_0013BB50 -- 124 bytes.
 *
 * A function of the boot executable at 0x0013BB50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads two vectors with func_001445B0 for the channel of a handle. When the
 * handle is not valid, sets the vectors that were asked for to 0 and returns
 * the error code.
 */

typedef struct Vector3 {
    float x;
    float y;
    float z;
} Vector3;

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001445B0(void *channel, Vector3 *a, Vector3 *b);

int func_0013BB50(unsigned int handle, Vector3 *a, Vector3 *b)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (a) a->x = a->y = a->z = 0.0f;
        if (b) b->x = b->y = b->z = 0.0f;
        return result;
    }
    return func_001445B0(channel, a, b);
}
