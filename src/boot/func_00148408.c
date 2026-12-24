/* func_00148408 -- 196 bytes.
 *
 * A function of the boot executable at 0x00148408; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 50 unless the bit 0x20 of the flags is set. Otherwise it asks two
 * functions for a value each and passes on their errors. Two zeros return 0.
 * Two ones clear the bit 0x2 of the flags, any other pair clears the bit 0x20,
 * and the result is 50.
 */

typedef struct Object {
    char pad_00[0x104];
    unsigned int flags; /* 0x104 */
} Object;

extern int func_00148A38(Object *self, int *value, int arg2);
extern int func_00148A40(Object *self, int *value, int arg2);

int func_00148408(Object *self, int arg1)
{
    int first, second;
    int result;
    if (!(self->flags & 0x20)) return 50;
    result = func_00148A38(self, &first, arg1);
    if (result) return result;
    result = func_00148A40(self, &second, arg1);
    if (result) return result;
    if (first == 0 && second == 0) return 0;
    if (first != 1 || second != 1) {
        self->flags &= ~0x20;
        return 50;
    }
    self->flags &= ~2;
    return 50;
}
