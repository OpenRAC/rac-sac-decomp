/* func_00143990 -- 128 bytes.
 *
 * A function of the boot executable at 0x00143990; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Switches the state kept at offset 0x0C of the object on or off through
 * method 1 of the object. Switching on does nothing when the state is
 * already set. Returns 0 or the error code of the method, which leaves the
 * state unchanged.
 */

typedef struct Object Object;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int on);
} Method;
struct Object {
    char pad_00[0x0C];
    int active;
    char pad_10[0x1A8];
    Method *methods;
};

int func_00143990(Object *self, int on)
{
    int result;
    if (on) {
        if (self->active) return 0;
        result = self->methods[1].call((char *)self + self->methods[1].delta, on);
        if (result) return result;
        self->active = 1;
    } else {
        result = self->methods[1].call((char *)self + self->methods[1].delta, 0);
        if (result) return result;
        self->active = 0;
    }
    return 0;
}
