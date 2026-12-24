/* func_001696B0 -- 64 bytes.
 *
 * A function of the boot executable at 0x001696B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a name of at most 255 characters into the object. Returns 0, or 37
 * without a name.
 */

typedef struct Object {
    char pad_00[0x28];
    char name[256];             /* 0x028 */
} Object;

extern char *func_00153328(char *out, const char *in, int size);

int func_001696B0(Object *self, const char *name)
{
    if (!name) {
        return 37;
    }
    func_00153328(self->name, name, sizeof(self->name));
    self->name[sizeof(self->name) - 1] = 0;
    return 0;
}
