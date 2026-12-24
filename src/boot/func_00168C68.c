/* func_00168C68 -- 128 bytes.
 *
 * A function of the boot executable at 0x00168C68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Switches a state of the object on or off through its method 1 and keeps the
 * new state at 0x0C. Switching on does nothing when the state is on already.
 * Returns 0 or the error of the method.
 */

typedef struct Method {
    short offset;           /* 0x0 */
    short index;            /* 0x2 */
    int (*call)();          /* 0x4 */
} Method;

typedef struct File {
    char pad_000[0x0C];
    int active;             /* 0x00C */
    char pad_010[0x184];
    const Method *methods;  /* 0x194 */
} File;

int func_00168C68(File *self, int active)
{
    int result;

    if (active) {
        if (!self->active) {
            result = self->methods[1].call((char *)self + self->methods[1].offset, active);
            if (result) return result;
            self->active = 1;
        }
    } else {
        result = self->methods[1].call((char *)self + self->methods[1].offset, 0);
        if (result) return result;
        self->active = 0;
    }
    return 0;
}
