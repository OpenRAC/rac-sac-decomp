/* func_00152EC0 -- 96 bytes.
 *
 * A function of the boot executable at 0x00152EC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls a method of the object with 2 when a value is given and with 1 when
 * it is zero, then keeps the value in the object. An error of the method is
 * returned.
 */

typedef struct Table {
    char pad_00[0x138];
    short modeOffset;                     /* 0x138 */
    short pad_13A;
    int (*setMode)(void *self, int mode); /* 0x13C */
} Table;

typedef struct Object {
    char pad_00[0x34];
    int field_34;
    char pad_38[0x130 - 0x38];
    Table *table;                         /* 0x130 */
} Object;

int func_00152EC0(Object *self, int value)
{
    int result;

    if (!value) {
        result = self->table->setMode((char *)self + self->table->modeOffset, 1);
        if (result) return result;
    } else {
        result = self->table->setMode((char *)self + self->table->modeOffset, 2);
        if (result) return result;
    }
    self->field_34 = value;
    return 0;
}
