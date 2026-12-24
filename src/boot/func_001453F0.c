/* func_001453F0 -- 348 bytes.
 *
 * A function of the boot executable at 0x001453F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Collects the memory use of a channel in a local tracker: method 2 is
 * called once without the tracker and once with it. The tracker is copied
 * out on request, and the total that func_00149528 gives for the two
 * bit masks is stored on request. Returns the result of a call that fails,
 * otherwise 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Channel {
    char pad_00[0x1B8];
    Method *methods;
} Channel;
typedef struct Tracker {
    int counts[48];
} Tracker;

extern void *func_00149470(Tracker *self);
extern int func_00149528(Tracker *self, unsigned int a, unsigned int b);

int func_001453F0(Channel *self, unsigned int a, unsigned int b, int *total, Tracker *details)
{
    Tracker tracker;
    int r;
    if (total) *total = 0;
    func_00149470(&tracker);
    r = self->methods[2].call((char *)self + self->methods[2].delta, 0);
    if (r) return r;
    r = self->methods[2].call((char *)self + self->methods[2].delta, &tracker);
    if (r) return r;
    if (details) *details = tracker;
    if (total) *total = func_00149528(&tracker, a, b);
    return 0;
}
