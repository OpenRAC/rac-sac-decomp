/* func_00153150 -- 348 bytes.
 *
 * A function of the boot executable at 0x00153150; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up a block of 192 bytes and has a method of the object called first
 * without it, then with it to fill it. The block is copied to one
 * destination and a value worked out from it and two arguments is stored in
 * the other. An error of the method is returned.
 */

typedef struct Block {
    int words[48];
} Block;

typedef struct Table {
    char pad_00[0x10];
    short fillOffset;                       /* 0x10 */
    short pad_12;
    int (*fill)(void *self, Block *block);  /* 0x14 */
} Table;

typedef struct Object {
    char pad_00[0x130];
    Table *table;                           /* 0x130 */
} Object;

extern void *func_00149470(Block *block);
extern int func_00149528(Block *block, unsigned int a, unsigned int b);

int func_00153150(Object *self, unsigned int a, unsigned int b, int *value, Block *copy)
{
    Block block;
    int result;

    if (value) *value = 0;
    func_00149470(&block);
    result = self->table->fill((char *)self + self->table->fillOffset, 0);
    if (result) return result;
    result = self->table->fill((char *)self + self->table->fillOffset, &block);
    if (result) return result;
    if (copy) *copy = block;
    if (value) *value = func_00149528(&block, a, b);
    return 0;
}
