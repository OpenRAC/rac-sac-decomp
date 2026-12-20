/* Init__13ApePs2MemHeapPvUib -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the dlmalloc space over the given base and size, then records
 * the base, size, flag and space handle in the heap object and clears two
 * trailing flag bytes.
 */

struct ApePs2MemHeap {
    void *base;                 /* 0x00 */
    unsigned int size;          /* 0x04 */
    void *mspace;              /* 0x08 */
    unsigned char flag0C;       /* 0x0C */
    unsigned char zero0D;       /* 0x0D */
    unsigned char zero0E;       /* 0x0E */
};

extern void *dl_mspace_create_with_base(void *base, unsigned int size, int locked);

void Init__13ApePs2MemHeapPvUib(struct ApePs2MemHeap *self, void *base, unsigned int size, int flag)
{
    void *mspace;

    mspace = dl_mspace_create_with_base(base, size, 0);
    self->base = base;
    self->size = size;
    self->flag0C = flag;
    self->mspace = mspace;
    self->zero0D = 0;
    self->zero0E = 0;
}
