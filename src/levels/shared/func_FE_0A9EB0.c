/* func_FE_0A9EB0 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carves a block out of a memory region, padding the start so the payload
 * (eight bytes past the block header) is 16-byte aligned, writes the block
 * header and footer, and records the block on the owner object.
 */

extern unsigned int D_FE_00248498;

typedef struct BlockOwner {
    char pad_00[0xC];
    unsigned int size;           /* 0x0C */
    char pad_10[0x8];
    unsigned int block;          /* 0x18 */
    unsigned int tag;            /* 0x1C */
} BlockOwner;

void func_FE_0A9EB0(BlockOwner *self, unsigned int start, unsigned int size)
{
    unsigned int pad;

    if (((start + 8) & 0xF) != 0) {
        pad = (-((start + 8) & 0xF)) & 0xF;
    } else {
        pad = 0;
    }
    start += pad;
    size -= pad;
    self->block = start;
    self->size = size;
    *(unsigned int *)(start + 4) = size | 1;
    *(unsigned int *)(start + size + 4) = 0x38;
    self->tag = D_FE_00248498;
}
