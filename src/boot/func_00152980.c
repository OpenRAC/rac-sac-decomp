/* func_00152980 -- 92 bytes.
 *
 * A function of the boot executable at 0x00152980; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the name of the object, at most 256 characters, or a default text
 * when it has none. Returns 37 without a destination, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x1C];
    char *name;   /* 0x1C */
} Object;

extern char D_002011E8[];
extern char *func_00153328(char *to, const char *from, int count);

int func_00152980(Object *self, char *name, int length)
{
    if (!name) return 37;
    if (length > 256) length = 256;
    if (self->name) {
        func_00153328(name, self->name, length);
    } else {
        func_00153328(name, D_002011E8, length);
    }
    return 0;
}
