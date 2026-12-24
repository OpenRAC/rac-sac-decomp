/* func_00170148 -- 128 bytes.
 *
 * A function of the boot executable at 0x00170148; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Switches a stream on or off through virtual function 1 and keeps the state
 * at 0x134. Switching on a stream that is already on does nothing. Returns
 * the error of the virtual function or 0.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, int on);
} VirtualEntry;

typedef struct Stream {
    char pad_000[0x130];
    VirtualEntry *vtable; /* 0x130 */
    int active;           /* 0x134 */
} Stream;

int func_00170148(Stream *self, int on)
{
    int result;

    if (on) {
        if (self->active) {
            return 0;
        }
        result = self->vtable[1].func((char *)self + self->vtable[1].delta, on);
        if (result) {
            return result;
        }
        self->active = 1;
    } else {
        result = self->vtable[1].func((char *)self + self->vtable[1].delta, 0);
        if (result) {
            return result;
        }
        self->active = 0;
    }
    return 0;
}
