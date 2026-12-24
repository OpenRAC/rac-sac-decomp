/* func_0013DA88 -- 128 bytes.
 *
 * A function of the boot executable at 0x0013DA88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Switches an object on or off through its second method. Switching on an
 * object that is on already does nothing. Returns the error code of the method,
 * otherwise 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int on);
} Method;
typedef struct Object {
    char pad_00[0xC];
    int on;
    char pad_10[0x54];
    Method *methods;
} Object;

int func_0013DA88(Object *self, int on)
{
    int result;
    if (on) {
        if (!self->on) {
            result = self->methods[1].call((char *)self + self->methods[1].delta, on);
            if (result) return result;
            self->on = 1;
        }
    } else {
        result = self->methods[1].call((char *)self + self->methods[1].delta, 0);
        if (result) return result;
        self->on = 0;
    }
    return 0;
}
