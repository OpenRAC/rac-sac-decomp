/* func_0013E5A8 -- 44 bytes.
 *
 * A function of the boot executable at 0x0013E5A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the head unit of a group. Returns 37 without a place for the result
 * and 16 when the group has no head, otherwise 0.
 */

typedef struct Group {
    char pad_00[0x18];
    void *head;
} Group;

int func_0013E5A8(Group *self, void **out)
{
    if (!out) return 37;
    if (!self->head) {
        *out = 0;
        return 16;
    }
    *out = self->head;
    return 0;
}
