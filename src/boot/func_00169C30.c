/* func_00169C30 -- 128 bytes.
 *
 * A function of the boot executable at 0x00169C30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Switches the object on or off through the second entry of its function
 * table and keeps the state in the word at 0x198. Does nothing when it is to
 * be switched on and is on already. Returns the result of the table function
 * when that is not 0, else 0.
 */

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)(void *self, int on);
} VirtualEntry;

typedef struct Object {
    char pad_000[0x194];
    const VirtualEntry *functions;  /* 0x194 */
    int isOn;                       /* 0x198 */
} Object;

int func_00169C30(Object *self, int on)
{
    int result;

    if (on) {
        if (self->isOn) return 0;
        result = self->functions[1].function((char *)self + self->functions[1].delta, on);
        if (result) return result;
        self->isOn = 1;
    } else {
        result = self->functions[1].function((char *)self + self->functions[1].delta, 0);
        if (result) return result;
        self->isOn = 0;
    }
    return 0;
}
