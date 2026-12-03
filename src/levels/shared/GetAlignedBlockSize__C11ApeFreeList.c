/* Round up the payload size and include the node header. */

struct ApeFreeList {
    unsigned char prefix[0x28];
    unsigned int blockSize;
};

extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);

unsigned int GetAlignedBlockSize__C11ApeFreeList(const struct ApeFreeList *self)
{
    return ApeAlign__H1ZUi_X01Ui_X01(self->blockSize, 16) + 16;
}
