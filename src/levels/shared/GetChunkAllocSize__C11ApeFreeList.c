/* GetChunkAllocSize__C11ApeFreeList -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the size of one chunk: its blocks and a 16-byte header.
 */

typedef struct ApeFreeList {
    char pad_00[0x30];
    unsigned short blocksPerChunk;          /* 0x30 */
} ApeFreeList;

extern unsigned int GetAlignedBlockSize__C11ApeFreeList(const ApeFreeList *self);

unsigned int GetChunkAllocSize__C11ApeFreeList(const ApeFreeList *self)
{
    return GetAlignedBlockSize__C11ApeFreeList(self) * self->blocksPerChunk + 0x10;
}
