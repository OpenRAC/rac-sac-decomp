/* func_0013BB00 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013BB00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes two vectors to func_00141C68 for the channel of a handle. When the
 * handle is not valid, returns the error code instead.
 */

typedef struct Vector3 {
    float x;
    float y;
    float z;
} Vector3;

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00141C68(void *channel, Vector3 *a, Vector3 *b);

int func_0013BB00(unsigned int handle, Vector3 *a, Vector3 *b)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) return result;
    return func_00141C68(channel, a, b);
}
