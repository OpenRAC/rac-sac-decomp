/* func_00169750 -- 128 bytes.
 *
 * A function of the boot executable at 0x00169750; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Switches the state at 0x198 on or off through the first virtual function. Turning
 * it on does nothing when it is already on. Returns 0 or the result of the failed
 * call.
 */

typedef struct Object Object;

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)();
} VirtualEntry;

struct Object {
    char pad_00[0x194];
    const VirtualEntry *table;  /* 0x194 */
    int active;                 /* 0x198 */
};

int func_00169750(Object *self, int active)
{
    int result;

    if (active) {
        if (!self->active) {
            result = self->table[1].function((char *)self + self->table[1].delta, active);
            if (result) {
                return result;
            }
            self->active = 1;
        }
    } else {
        result = self->table[1].function((char *)self + self->table[1].delta, 0);
        if (result) {
            return result;
        }
        self->active = 0;
    }
    return 0;
}
