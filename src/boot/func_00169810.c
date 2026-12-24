/* func_00169810 -- 172 bytes.
 *
 * A function of the boot executable at 0x00169810; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Measures a name, as 16-bit characters when the flag 4 of the object is set. An
 * empty name gives 23; otherwise the name is copied into a local buffer and from
 * there into the object, and func_00149590 receives the name, a string, the flag
 * and the address of the handle at 0x19C. Returns the first result that is not 0.
 */

typedef struct Object {
    char pad_00[0x184];
    int flags;                  /* 0x184 */
    char pad_188[0x14];
    void *handle;               /* 0x19C */
} Object;

extern const char D_00201EF0[];

extern int func_001704A0(const void *text);
extern int func_001532B0(const char *text);
extern char *func_001532E8(char *out, const char *in);
extern int func_001696B0(Object *self, const char *name);
extern int func_00149590(const char *name, const char *mode, int wide,
                         unsigned int *size, void **handle);

int func_00169810(Object *self, const char *name, unsigned int *size)
{
    char buffer[2048];
    int length;
    int result;

    if (self->flags & 4) {
        length = func_001704A0(name);
    } else {
        length = func_001532B0(name);
    }
    if (!length) {
        return 23;
    }
    func_001532E8(buffer, name);
    result = func_001696B0(self, buffer);
    if (result) {
        return result;
    }
    return func_00149590(name, D_00201EF0, (self->flags >> 2) & 1, size, &self->handle);
}
