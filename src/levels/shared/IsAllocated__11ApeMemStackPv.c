/* IsAllocated__11ApeMemStackPv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an address lies between the start of the block and the
 * current end of the stack.
 */

typedef struct ApeMemStack {
    void *block;                    /* 0x00 */
    char *end;                      /* 0x04 */
    char *base;                     /* 0x08 */
    unsigned int size;              /* 0x0C */
    int pool;                       /* 0x10 */
} ApeMemStack;

int IsAllocated__11ApeMemStackPv(ApeMemStack *self, void *address)
{
    if ((char *)address >= (char *)self->block && (char *)address <= self->end) {
        return 1;
    }
    return 0;
}
