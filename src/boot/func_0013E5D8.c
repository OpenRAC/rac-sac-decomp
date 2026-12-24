/* func_0013E5D8 -- 92 bytes.
 *
 * A function of the boot executable at 0x0013E5D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the name of a group, at most 256 characters, or a constant text when
 * it has none. Returns 37 without a place for the name, otherwise 0.
 */

typedef struct Group {
    char pad_00[0x38];
    char *name;
} Group;
extern char *func_00153328(char *to, const char *from, int count);
extern const char D_00200620[];

int func_0013E5D8(Group *self, char *name, int length)
{
    if (!name) return 37;
    if (length > 256) length = 256;
    if (self->name) {
        func_00153328(name, self->name, length);
    } else {
        func_00153328(name, D_00200620, length);
    }
    return 0;
}
