/* FreeStack__11ApeMemStack -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the block of the stack, if it has one, and clears its pointers. The
 * block pointer is cleared a second time after the release.
 */

typedef struct ApeMemStack {
    void *block;                    /* 0x00 */
    char *end;                      /* 0x04 */
    char *base;                     /* 0x08 */
    unsigned int size;              /* 0x0C */
    int pool;                       /* 0x10 */
} ApeMemStack;

extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

void FreeStack__11ApeMemStack(ApeMemStack *self)
{
    if (self->block != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->block, self->pool);
        self->block = 0;
    }
    self->base = 0;
    self->end = 0;
    self->block = 0;
}
