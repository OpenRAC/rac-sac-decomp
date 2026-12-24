/* func_0014B448 -- 128 bytes.
 *
 * A function of the boot executable at 0x0014B448; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Switches the object on or off through the second entry of its table.
 * Switching on is skipped when the object is on already. Returns the
 * result of the table's routine when it is not 0; otherwise records the
 * new state and returns 0.
 */

typedef struct {
    short offset;
    short index;
    int (*function)(void *self, int active);
} Entry;

typedef struct {
    char pad_000[0x0C];
    int enabled;            /* 0x00C */
    char pad_010[0x244];
    const Entry *table;     /* 0x254 */
} Object;

int func_0014B448(Object *self, int active)
{
    int result;

    if (active) {
        if (!self->enabled) {
            result = self->table[1].function((char *)self + self->table[1].offset, active);
            if (result) return result;
            self->enabled = 1;
        }
    } else {
        result = self->table[1].function((char *)self + self->table[1].offset, 0);
        if (result) return result;
        self->enabled = 0;
    }
    return 0;
}
