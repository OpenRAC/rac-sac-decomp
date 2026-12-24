/* func_00152A58 -- 92 bytes.
 *
 * A function of the boot executable at 0x00152A58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears the two results, then has func_0016AAD8 count the entries of the list
 * of the voice, all of them and those in use.
 * Returns 37 when neither result is wanted and 0 when there is no voice or
 * no list.
 */

typedef struct Voice {
    char pad_00[0xF8];
    void *field_F8;
} Voice;

typedef struct Object {
    char pad_00[0x3C];
    Voice *voice;   /* 0x3C */
} Object;

extern int func_0016AAD8(void *list, int *count, int *usedCount);

int func_00152A58(Object *self, int *count, int *usedCount)
{
    if (!count && !usedCount) return 37;
    if (count) *count = 0;
    if (usedCount) *usedCount = 0;
    if (self->voice && self->voice->field_F8) {
        return func_0016AAD8(self->voice->field_F8, count, usedCount);
    }
    return 0;
}
