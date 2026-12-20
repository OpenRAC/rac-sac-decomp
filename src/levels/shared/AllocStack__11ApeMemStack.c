/* AllocStack__11ApeMemStack -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates the stack's backing block from the shared allocator and sets
 * the base and end pointers, or clears them when the allocation fails.
 */

typedef struct ApeMemStack ApeMemStack;

struct ApeMemStack
{
    void *block;            /* 0x00 */
    char *end;              /* 0x04 */
    char *base;             /* 0x08 */
    unsigned int size;      /* 0x0C */
    void *pool;             /* 0x10 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);

void AllocStack__11ApeMemStack(ApeMemStack *self)
{
    void *p = _Alloc__6ApeMemUi10ApeMemPooli(self->size, self->pool, 16);

    self->block = p;
    if (p != 0)
    {
        self->base = p;
        self->end = (char *)p + self->size;
    }
    else
    {
        self->end = 0;
        self->base = 0;
    }
}
