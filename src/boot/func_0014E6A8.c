/* func_0014E6A8 -- 372 bytes.
 *
 * A function of the boot executable at 0x0014E6A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares a table of 48 words: func_0014E820 is called once without a table and
 * once with it, and the word at offset 0x0C notes that the table was filled. The
 * table is then copied to table when that is given, and the result of
 * func_00149528 goes to *result when that is given.
 * The original code tests the zero result again after it clears and after it sets
 * that word.
 */

typedef struct Object {
    char pad_00[0x0C];
    int field_0C;
} Object;
typedef struct Table {
    int items[48];
} Table;
extern void *func_00149470(void *table);
extern int func_0014E820(Object *self, int *table);
extern int func_00149528(Table *table, void *first, void *second);
extern void *memcpy(void *to, const void *from, unsigned int size);

static __inline__ int Start(Object *self)
{
    int result = func_0014E820(self, 0);
    if (result) return result;
    self->field_0C = 0;
    return 0;
}

static __inline__ int Fill(Object *self, Table *table)
{
    if (!self->field_0C) {
        int result = func_0014E820(self, table->items);
        if (result) return result;
        self->field_0C = 1;
    }
    return 0;
}

int func_0014E6A8(Object *self, void *first, void *second, int *result, Table *table)
{
    Table local;
    int error;
    if (result) *result = 0;
    func_00149470(&local);
    error = Start(self);
    if (error) return error;
    error = Fill(self, &local);
    if (error) return error;
    if (table) memcpy(table, &local, sizeof(Table));
    if (result) *result = func_00149528(&local, first, second);
    return 0;
}
