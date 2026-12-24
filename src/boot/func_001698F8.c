/* func_001698F8 -- 208 bytes.
 *
 * A function of the boot executable at 0x001698F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00149A20 with the handle of the object, a buffer and a size. When
 * the value from func_00149F08 differs from the field at 0x18 of the owner,
 * func_00168DA0 is called with 1 before and with 0 after it. The count it gives
 * is stored when asked for. Returns its result, or 22 when that is 0 and the
 * count differs from the size.
 */

typedef struct Owner {
    char pad_00[0x18];
    unsigned int id;      /* 0x18 */
} Owner;

typedef struct Object {
    char pad_00[0x188];
    Owner *owner;               /* 0x188 */
    char pad_18C[0x10];
    void *handle;               /* 0x19C */
} Object;

extern int func_00149F08(unsigned int *id);
extern int func_00168DA0(int enter);
extern int func_00149A20(void *handle, void *buffer, unsigned int size,
                         unsigned int *read);

int func_001698F8(Object *self, void *buffer, unsigned int size, unsigned int *read)
{
    unsigned int id = 0;
    unsigned int count;
    int result;

    func_00149F08(&id);
    if (self->owner && id != self->owner->id) {
        func_00168DA0(1);
    }
    result = func_00149A20(self->handle, buffer, size, &count);
    if (self->owner && id != self->owner->id) {
        func_00168DA0(0);
    }
    if (read) {
        *read = count;
    }
    if (!result && size != count) {
        return 22;
    }
    return result;
}
