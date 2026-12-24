/* func_0013B518 -- 240 bytes.
 *
 * A function of the boot executable at 0x0013B518; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads eight values of the channel of a handle with func_00144280. When the
 * handle is not valid, sets the values that were asked for to 0 and returns
 * the error code.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00144280(void *channel, float *a, float *b, float *c, float *d, float *e, float *f, float *g, float *h);

int func_0013B518(unsigned int handle, float *a, float *b, float *c, float *d, float *e, float *f, float *g, float *h)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (a) *a = 0;
        if (b) *b = 0;
        if (c) *c = 0;
        if (d) *d = 0;
        if (e) *e = 0;
        if (f) *f = 0;
        if (g) *g = 0;
        if (h) *h = 0;
        return result;
    }
    return func_00144280(channel, a, b, c, d, e, f, g, h);
}
